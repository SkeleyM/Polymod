#pragma once

#include <Geometry/Formats/AbstractGeometryFormat.h>
#include <Renderer/Material.h>

#include <memory>
#include <optional>

namespace GeometryFormat {
    class WavefrontObj : public AbstractGeometryFormat {
    private:
		std::optional<std::shared_ptr<Material>> current_material;
    public:
        std::vector<std::string> mtl_libraries;
		std::optional<std::filesystem::path> material_base_path{ std::nullopt };

        WavefrontObj(GeometryFormatSpec spec) {
            this->spec = spec;
        } 
        
        // When providing a base path the deserialiser will search for materials in the same directory and load them if they exist. 
        // If not it will not search for materials and will use a default material instead.
        std::string serialize(Geometry geometry);
		std::string serialize_materials(std::vector<std::shared_ptr<MaterialSpec>>);
        std::optional<Geometry> deserialize(std::string source);
		void deserialize_materials(std::string source, std::filesystem::path mtl_base_path);
    };
}