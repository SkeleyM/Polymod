#include <Geometry/Geometry.h>
#include <Renderer/Material.h>

Geometry::Geometry(std::string name) {
	this->name = name;
	this->connections.reserve(100);
}

void Geometry::calculate_face_normals(int face_index, GeometryShadingType shading_type) {
	Face& face = this->faces[face_index];
	face.shading_type = shading_type;
	if (shading_type == SHADE_FLAT) {
		for (int v = 0; v < this->faces[face_index].vertices.size(); v++) {
			int vertex_id = face.vertices[v];
			Vector3 normal_vector = Vector3(0.0f);
			auto& neighbours = this->get_neighbours(face.vertices[v]);
			for (int n = 0; n < neighbours.size(); n++) {
				if (std::find(face.vertices.begin(), face.vertices.end(), neighbours[n]) == face.vertices.end()) {
					Vector3 current_vertex_pos = this->get_vertex(vertex_id).position;
					Vector3 edge_vertex_pos = this->get_vertex(neighbours[n]).position;
					Vector3 edge_vector = edge_vertex_pos - current_vertex_pos;
					normal_vector += edge_vector;
				}
			}
			//this->get_vertex(vertex_id).normal = glm::normalize(normal_vector);
			face.face_normal = -glm::normalize(normal_vector);
		}
	}
	else if (shading_type == SHADE_SMOOTH) {
		for (int v = 0; v < this->faces[face_index].vertices.size(); v++) {
			int vertex_id = face.vertices[v];
			Vector3 normal_vector = Vector3(0.0f);
			auto& neighbours = this->get_neighbours(face.vertices[v]);
			for (int n = 0; n < neighbours.size(); n++) {
					Vector3 current_vertex_pos = this->get_vertex(vertex_id).position;
					Vector3 edge_vertex_pos = this->get_vertex(neighbours[n]).position;
					Vector3 edge_vector = edge_vertex_pos - current_vertex_pos;
					normal_vector += edge_vector;
			}

			this->get_vertex(vertex_id).normal = -glm::normalize(normal_vector);
		}
	}
}

int Geometry::add_vertex(Vector3 vertex) {
	Vertex vert = Vertex(vertex);
	this->vertices.push_back(vert);
	this->connections.push_back(std::vector<int>());
	return this->vertices.size() - 1;
}

Vertex& Geometry::get_vertex(int v_id) {
	return this->vertices[v_id];
}

size_t Geometry::get_vertex_count() {
	return this->vertices.size();
}


std::vector<int> Geometry::get_all_vertex_ids() {
	std::vector<int> ids;
	ids.reserve(this->vertices.size());
	for (int v = 0; v < this->vertices.size(); v++) {
		ids.push_back(v);
	}
	return ids;
}

std::vector<Face>& Geometry::get_faces() {
	return this->faces;
}

void Geometry::add_connection(int v1, int v2) {
	// Check if the connection already exists
	// only need to check one, since the graph is biderectional
	if (std::find(this->connections[v1].begin(), this->connections[v1].end(), v2) != this->connections[v1].end()) {
		return;
	}
	this->connections[v1].push_back(v2);
	this->connections[v2].push_back(v1);
}

std::optional<Face*> Geometry::define_face(std::vector<int> vertices) {
	auto loop_result = this->get_loop(vertices);

	// Not a valid face as there isnt a loop of connections
	if (!loop_result.has_value()) {
		return std::nullopt;
	}

	this->faces.push_back(Face(loop_result.value()));
	return &this->faces.back();
}

const std::vector<int>& Geometry::get_neighbours(int vertex) {
	return this->connections[vertex];
}

const std::vector<std::vector<int>>& Geometry::get_connections() {
	return this->connections;
}

// Vertices: vertex id's 
// Returns the vertices in order of the loop, or nullopt if there is no loop between the vertices
std::optional<std::vector<int>> Geometry::get_loop(std::vector<int> vertices) {
	// Depth first search
	std::vector<int> visited;
	std::stack<int> collapsed;
	
	int current = vertices[0];
	collapsed.push(current);

	while (collapsed.size() != 0) {
		current = collapsed.top();
		collapsed.pop();
		visited.push_back(current);

		auto& neighbours = this->get_neighbours(current);
		for (int v : neighbours) {
			// If we havent already visited this node (prevents backtracking and repeating)
			// and it is one of the vertices in our loop
			if (std::find(visited.begin(), visited.end(), v) == visited.end() &&
				std::find(vertices.begin(), vertices.end(), v) != vertices.end()) {
				collapsed.push(v);
				break;
			}
		}
	}

	// If all the visited nodes arent the same as the input 
	// then it is not a loop
	if (visited.size() != vertices.size()) {
		return std::nullopt;
	}
	
	return visited;
}

bool Geometry::are_vertices_connected(int v1, int v2) {
	for (auto v : this->get_neighbours(v1)) {
		if (v == v2) 
			return true;
	}
	return false;
}

void Geometry::calculate_normals(GeometryShadingType shading_type) {
	for (int f = 0; f < this->faces.size(); f++)
		this->calculate_face_normals(f, shading_type);
} 

Vector3 Geometry::get_center() {
	Vector3 total = { 0.0f, 0.0f, 0.0f };
	for (Vertex& v : this->vertices) 
		total += v.position;
	total /= this->vertices.size();
	return total;
}

Vector3 Geometry::get_center_of_faces(std::vector<Face> faces) {
	Vector3 total = { 0.0f, 0.0f, 0.0f };
	int total_vertices = 0;
	for (Face& face: faces) {
		total_vertices += face.vertices.size();
		for (int& vertex_id: face.vertices) {
			Vertex vertex = this->get_vertex(vertex_id);
			total += vertex.position;
		}
	}
	total /= total_vertices;
	return total;
}

void Geometry::join(std::vector<Geometry> geometry) {
	for (Geometry& current : geometry) {
		// this will be the base we will add the vertex ids to
		int vertex_offset = this->vertices.size();

		for (int v = 0; v < current.vertices.size(); v++) {
			Vertex& vertex = current.get_vertex(v);
			this->vertices.push_back(vertex);

			// Add all the connections between vertices
			auto& current_connections = current.connections[v];
			for (int c = 0; c < current_connections.size(); c++)
				current_connections[c] += vertex_offset;

			this->connections.push_back(current_connections);
		}

		// Add all the faces
		auto& current_faces = current.faces;
		for (int f = 0; f < current_faces.size(); f++) {
			for (int i = 0; i < current_faces[f].vertices.size(); i++) {
				current_faces[f].vertices[i] += vertex_offset;
			}
			this->faces.push_back(current_faces[f]);
		}
	}
}

std::shared_ptr<Mesh> Geometry::triangulate(SelectedGeometry highlight_selection, Vector3 highlight_colour) {
	// Each material gets its own mesh as there is only 1 material per mesh
	// Maps the name of the material to its corresponding triangle vector
	std::unordered_map<std::shared_ptr<Material>, std::vector<Triangle>> material_mesh_map = {};
	auto default_material = Material::create_default("default");

	std::vector<Face> faces_selection = highlight_selection.selected_faces.has_value() ? highlight_selection.selected_faces.value() : std::vector<Face>();

	for (Face face : this->faces) {
		// Initialise vector of triangles for material if it doesn't exist yet
		if (face.material && material_mesh_map.find(face.material) == material_mesh_map.end()) {
			material_mesh_map[face.material] = {};
		}

		// Highlight face if its in the selection
		bool highlight_face = std::find(faces_selection.begin(), faces_selection.end(), face) != faces_selection.end();

		std::vector<TriangleIds> triangle_ids = face.triangulate();
		for (auto& triangle_id : triangle_ids) {
			Vertex v0 = this->vertices[triangle_id.v0];
			Vertex v1 = this->vertices[triangle_id.v1];
			Vertex v2 = this->vertices[triangle_id.v2];

			// Set vertex colour to face colour
			v0.colour = face.face_colour;
			v1.colour = face.face_colour;
			v2.colour = face.face_colour;

			// Highlight the face
			if (highlight_face) {
				v0.colour = highlight_colour;
				v1.colour = highlight_colour;
				v2.colour = highlight_colour;
			}

			if (face.shading_type == SHADE_FLAT) {
				v0.normal = face.face_normal;
				v1.normal = face.face_normal;
				v2.normal = face.face_normal;
			}

			Triangle triangle = Triangle(v0, v1, v2);
			// A face may not have a material assigned to it, in which case we will use the default material
			std::vector<Triangle>& triangles = material_mesh_map[face.material ? face.material : default_material];
			triangles.push_back(triangle);
		}
	}

	static std::shared_ptr<Material> default_mat = Material::create_default("default");

	// Now iterate through all the materials and triangles and create a mesh for each
	std::vector<std::shared_ptr<Mesh>> meshes;
	for (auto& [mat, triangles] : material_mesh_map) {
		std::shared_ptr<Mesh> mesh = std::make_shared<Mesh>(triangles.data(), triangles.size());
		mesh->material = mat;
		mesh->transform = this->transform;
		meshes.push_back(mesh);
	}

	// If theres only 1 mesh , return it directly, otherwise create a new mesh that contains all the meshes
	if (meshes.size() == 1) {
		return meshes[0];
	}

	for (int i = 0; i < meshes.size()-1; i++) {
		meshes[i]->child = meshes[i+1];
	}

	auto& root_mesh = meshes[0];
	return root_mesh;
}

//Geometry Geometry::copy();