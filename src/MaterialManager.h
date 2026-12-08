#pragma once

#include <Renderer/Material.h>

#include <unordered_map>
#include <vector>
#include <optional>
#include <memory>

namespace Polymodel {
	class MaterialManager {
	private:
		std::vector<std::shared_ptr<MaterialSpec>> materials;
		std::unordered_map<std::shared_ptr<MaterialSpec>, std::shared_ptr<Material>> material_spec_map;
	public:
		std::vector<std::shared_ptr<MaterialSpec>>& get_materials();
		std::weak_ptr<MaterialSpec> get_material_spec(std::string name);
		std::optional<std::shared_ptr<Material>> get_material(std::weak_ptr<MaterialSpec> spec);
		std::shared_ptr<MaterialSpec> create_new(std::string name);
		void add_existing_material(std::shared_ptr<MaterialSpec> spec, std::shared_ptr<Material> material);
		void delete_material(std::string name);

		// Update material with spec
		void update_material(std::weak_ptr<MaterialSpec> spec);
	};
}