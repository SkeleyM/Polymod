#include <MaterialManager.h>

std::vector<std::shared_ptr<MaterialSpec>>& Polymodel::MaterialManager::get_materials() {
	return this->materials;
}

std::weak_ptr<MaterialSpec> Polymodel::MaterialManager::get_material_spec(std::string name) {
	for (int i = 0; i < this->materials.size(); i++) {
		if (this->materials[i]->name == name) {
			return this->materials[i];
		}
	}
	return {};
}

std::optional<std::shared_ptr<Material>> Polymodel::MaterialManager::get_material(std::weak_ptr<MaterialSpec> spec) {
	std::shared_ptr<MaterialSpec> locked = spec.lock();
	if (this->material_spec_map.find(locked) != this->material_spec_map.end()) {
		return this->material_spec_map[locked];
	}
	return std::nullopt;
}

std::shared_ptr<MaterialSpec> Polymodel::MaterialManager::create_new(std::string name) {
	auto new_spec = std::make_shared<MaterialSpec>();
	new_spec->name = name;
	this->materials.push_back(new_spec);
	return new_spec;
}

void Polymodel::MaterialManager::add_existing_material(std::shared_ptr<MaterialSpec> spec, std::shared_ptr<Material> material) {
	assert(spec->name == material->material_name);
	this->materials.push_back(spec);
	this->material_spec_map[spec] = material;
}

void Polymodel::MaterialManager::delete_material(std::string name) {
	for (auto i = this->materials.begin(); i < this->materials.end(); i++) {
		if (i->get()->name == name) {
			this->materials.erase(i);
		}
	}
}

void Polymodel::MaterialManager::update_material(std::weak_ptr<MaterialSpec> spec) {
	auto material_spec = spec.lock();
	auto& material = this->material_spec_map[material_spec];
	// If the material doesn't exist yet, create a new one
	if (material == nullptr) {
		this->material_spec_map[material_spec] = Material::from_material_spec(*material_spec);
	}
	*material = *Material::from_material_spec(*material_spec);
}