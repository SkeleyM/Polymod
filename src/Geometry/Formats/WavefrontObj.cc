#include <Geometry/Formats/WavefrontObj.h>

#include <algorithm>
#include <fstream>
#include <sstream>

std::string GeometryFormat::WavefrontObj::serialize(Geometry geometry) {
    std::stringstream serialised;

    auto all_ids = geometry.get_all_vertex_ids();

    // Link material libraries
    for (auto& matlib : this->mtl_libraries) {
        serialised << "mtllib " << matlib << std::endl;
    }

    // Build the vertex table
    for (int v = 0; v < all_ids.size(); v++) {
        Vertex& vertex = geometry.get_vertex(all_ids[v]);

        serialised << "v "
            << vertex.position.x << ' '
            << vertex.position.y << ' '
            << vertex.position.z << std::endl;
    }

    // Build the normal table, if enabled
    if (this->spec.include_vertex_normals)
    for (int v = 0; v < all_ids.size(); v++) {
        Vertex& vertex = geometry.get_vertex(all_ids[v]);

        serialised << "vn "
            << vertex.normal.x << ' '
            << vertex.normal.y << ' '
            << vertex.normal.z << std::endl;
    }

    // Build the face table
    auto& all_faces = geometry.get_faces();
    // Organise the faces by the materials they use
    std::unordered_map<std::shared_ptr<Material>, std::vector<Face>> material_face_map;
    for (auto& face : all_faces) {
        material_face_map[face.material].push_back(face);
    }

    for (auto& [material, face_array] : material_face_map) {
        serialised << "usemtl " << material->material_name << std::endl;
        for (auto& face : face_array) {

            serialised << "f ";
            for (int v = 0; v < face.vertices.size(); v++) {
                // Offset id's by one because obj begins indexing at 1 not 0
                uint32_t v_id = face.vertices[v] + 1;
                serialised << v_id << "//" << v_id << ' ';
            }
            serialised << std::endl;
        }
    }

    return serialised.str();
}

std::string GeometryFormat::WavefrontObj::serialize_materials(std::vector<std::shared_ptr<MaterialSpec>> materials) {
    // Mapping to mtl file
    // Kd - Albedo colour
    // d - albedo colour alpha
    // map_Kd - Image map 

    std::stringstream serialized;

    for (auto& material : materials) {
        serialized << "newmtl " << material->name << std::endl;
        // Albedo colour
        serialized << "Kd " 
            << material->albedo_colour.r << ' '
            << material->albedo_colour.g << ' '
            << material->albedo_colour.b
            << std::endl;
        // Transparency
        serialized << "d " << material->albedo_colour.w << std::endl;
        // Image Texture
        if (material->texture) {
            serialized << "map_Kd " << material->name << "_tex" << std::endl;
        }
        serialized << std::endl; // Newline gap between material definitions
    }
    return serialized.str();
}

static Vector3 read_vector3_from_line(std::string line) {
    std::stringstream line_stream(line);
    std::string discard_v;
    line_stream >> discard_v;

    float x, y, z;
    line_stream >> x >> y >> z;

    Vector3 vector(x, y, z);
    return vector;
}

struct face_ids {
    int position{ -1 };
    int texture{ -1 };
    int normal{ -1 };
};

static std::vector<face_ids> read_face(std::string line) {
    std::stringstream line_stream(line);
    // discard leading 'f' keyword
    std::string discard;
    line_stream >> discard;

    auto offset = 2;

    std::vector<std::string> vert_entries;
    while (line_stream) {
        std::string vert;
        line_stream >> vert;
        if (vert.empty()) {
            break;
        }
        vert_entries.push_back(vert);
    }

    std::vector<face_ids> ids;
    for (auto& vert_entry : vert_entries) {
        // Read position
        size_t offset = 0;
        size_t id_pos = vert_entry.find('/');
        std::string pos_string = vert_entry.substr(0, id_pos);
        int position = std::atoi(pos_string.c_str()) - 1; 

        // Read texture
        offset = id_pos + 1;
        id_pos = vert_entry.find('/', offset);
        // No more ids to read
        if (id_pos == std::string::npos) {
            ids.push_back({position, -1, -1});
            continue;
        }
        std::string texture_string = vert_entry.substr(offset, id_pos-offset);
        int texture;
        // If they are the same, then the string looks like 'a//b', which omits the texture coordinate
        if (id_pos == offset) {
            texture = -1;
        }
        else {
            texture = std::atoi(texture_string.c_str()) - 1;
        }

        // Read normal
        // If theres no more ids then it is omitted
        if (offset >= vert_entry.size()) {
            ids.push_back({ position, texture, -1 });
            continue;
        }
        offset = id_pos + 1;
        id_pos = vert_entry.find('/', id_pos+1);
        // No more ids to read
        std::string normal_string = vert_entry.substr(offset, id_pos-offset);
        int normal = std::atoi(normal_string.c_str()) - 1; 
        ids.push_back({position, texture, normal});
    }

    return ids;
}

std::optional<Geometry> GeometryFormat::WavefrontObj::deserialize(std::string source) {
    Geometry geometry;

    // Check if we should search for materialsm, if this is false we ignore every material use case
    bool should_search_for_materials = this->material_base_path.has_value();

    std::stringstream source_stream(source);
    std::stringstream current_line_stream;
    std::string current_line;
    std::string keyword;

    std::vector<Vector3> normals;

    while (std::getline(source_stream, current_line)) {
        current_line_stream = std::stringstream(current_line);
        current_line_stream >> keyword;

        if (keyword == "v") {
            Vector3 position_vector = read_vector3_from_line(current_line);
            geometry.add_vertex(position_vector);
        }
        if (keyword == "vn") {
            Vector3 normal_vector = read_vector3_from_line(current_line);
            normals.push_back(normal_vector);
        }
        if (keyword == "f") {
            auto ids = read_face(current_line);

            std::vector<int> vertex_ids;
            vertex_ids.reserve(ids.size());

            // Set all the normals
            for (auto& id : ids) {
                // Invalid vertex id
                if (id.position > geometry.get_vertex_count()) {
                    return std::nullopt;
                }
                Vertex& get_vertex = geometry.get_vertex(id.position);
                if (id.normal != -1) {
                    // Invalid normal id
                    if (id.normal > normals.size()) {
                        return std::nullopt;
                    }
                    get_vertex.normal = normals[id.normal];
                }

                vertex_ids.push_back(id.position);
            }

            // Add the connections.
            for (int i = 0; i < ids.size() - 1; i++) {
				geometry.add_connection(ids[i].position, ids[i + 1].position);
            }

            // Define the face
            auto& face = geometry.define_face(vertex_ids);
            if (this->current_material.has_value() && face.has_value())
            {
                face.value()->material = this->current_material.value();
            }
        }
        if (keyword == "usemtl") {
            std::string material_name;
            current_line_stream >> material_name;

            // Try and find the material if we have it
            auto material = std::find_if(materials.begin(), materials.end(), [material_name](std::shared_ptr<Material> mat) {
                return mat->material_name == material_name;
                });

            if (material != materials.end()) {
                current_material = *material;
            }
            else {
                current_material = std::nullopt;
            }
        }
        if (keyword == "mtllib" && should_search_for_materials) {
            std::string material_path;
            current_line_stream >> material_path;

			std::filesystem::path mtl_path = this->material_base_path.value() / material_path;

			// Read the material file
			std::ifstream mtl_file(mtl_path);
			if (!mtl_file.is_open()) {
				return std::nullopt;
			}
			std::stringstream mtl_source;
			mtl_source << mtl_file.rdbuf();

            this->deserialize_materials(mtl_source.str(), this->material_base_path.value());
        }
    }
    return geometry;
}

void GeometryFormat::WavefrontObj::deserialize_materials(std::string source, std::filesystem::path mtl_base_path) {
    // Since the engines material system is still very basic the only definitions we care about are:
	// Kd <Vec3> - Diffuse colour
    // d <float> - Alpha transparency
    // Tr <float> - Inverted alpha (1 - d)
	// map_Kd - Diffuse texture map
    std::stringstream source_stream(source);
    std::stringstream current_line_stream;
    std::string current_line;

    // Used to match definitions
    std::string keyword;

	std::shared_ptr<MaterialSpec> current_material = nullptr;

    while (std::getline(source_stream, current_line)) {
        current_line_stream = std::stringstream(current_line);
        current_line_stream >> keyword;

		// Convert entire keyword to lowercase for case insensitive matching
		// since the mtl spec does not specify if keywords are case sensitive or not
        std::transform(keyword.begin(), keyword.end(), keyword.begin(), [](char c) { return std::tolower(c); });
        if (keyword == "newmtl") {
            std::string material_name;
			current_line_stream >> material_name;

            if (current_material) {
                this->material_specs.push_back(current_material);
                this->materials.push_back(Material::from_material_spec(*current_material));
            }

            current_material = std::make_shared<MaterialSpec>();
            current_material->name = material_name;
        }
        else if (keyword == "kd") {
            // Get the float values, which are in the rest of the line

			float r, g, b;
            current_line_stream >> r >> g >> b;
            // The values read were not all valid floats
            if (current_line_stream.fail()) {
                r = g = b = 1.0f;
            }

            if (current_material) {
				// Use the current alpha value of the material, since it is not defined in this line
                float alpha = current_material->albedo_colour.w;
                current_material->albedo_colour = { r, g, b, alpha };
            }
        }
        else if (keyword == "d") {
			float alpha;
            current_line_stream >> alpha;

            if (current_material) {
				current_material->albedo_colour.w = alpha;
            }
        }
        else if (keyword == "tr") {
            float alpha;
            current_line_stream >> alpha;

            if (current_material) {
                current_material->albedo_colour.w = 1 - alpha;
            }
        }
		else if (keyword == "map_kd") {
			std::string texture_path;
            current_line_stream >> texture_path;

			if (current_material) {
				current_material->texture = Image2d::from_image_file(mtl_base_path / texture_path);
			}
		}
    }

    // Add the final material to the list.
    if (current_material) {
        this->material_specs.push_back(current_material);
        this->materials.push_back(Material::from_material_spec(*current_material));
    }
}