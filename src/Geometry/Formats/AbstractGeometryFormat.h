#pragma once

#include <Geometry/Geometry.h>
#include <Geometry/Formats/GeometryFormatSpec.h>

#include <string>
#include <optional>



namespace GeometryFormat {
    class AbstractGeometryFormat {
    public:
        GeometryFormatSpec spec;
        // Materials that are parsed from files are stored here.
		std::vector<std::shared_ptr<MaterialSpec>> material_specs{ };
        std::vector<std::shared_ptr<Material>> materials{ };

        Geometry preprocess_geometry_with_spec(Geometry);
        virtual std::string serialize(Geometry) = 0;
        virtual std::optional<Geometry> deserialize(std::string) = 0;
    };
}