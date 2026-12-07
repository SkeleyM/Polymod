#pragma once

#include <ApplicationContext.h>
#include <MaterialManager.h>
#include <Renderer/Material.h>
#include <Geometry/Operations/EngineSpecific/AssignMaterial.h>
// Reusing this for the combobox abstraction
#include <Ui/OperationArguments/DropdownOperationArgument.h>

#include <string>

#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>

class MaterialPanel {
private:
	std::shared_ptr<MaterialSpec> selected_spec;
	std::optional<DropdownOperationArgument<std::shared_ptr<MaterialSpec>>> material_dropdown{ std::nullopt };

	std::string new_material_name;
public:
	MaterialPanel() {
		this->build_material_dropdown();
	}

	void build_material_dropdown() {
		std::vector<std::pair<std::string, std::shared_ptr<MaterialSpec>>> options;

		auto& app_context = ApplicationContext::get_instance();
		auto& project = app_context.get_project_manager();
		if (project.expired())
			return;

		auto& material_manager = project.lock()->get_material_manager();

		for (auto& mat : material_manager.get_materials()) {
			options.push_back(std::pair<std::string, std::shared_ptr<MaterialSpec>>(mat->name, mat));
		}

		material_dropdown = DropdownOperationArgument<std::shared_ptr<MaterialSpec>>("Material", &this->selected_spec, options);
	}

	void render(GeometryEditor& geometry_editor, Polymodel::MaterialManager& manager) {
		ImGui::BeginChild("Material Panel");

		ImGui::InputText("New Material Name", &this->new_material_name);
		if (ImGui::Button("Create")) {
			auto new_mat = manager.create_new(this->new_material_name);
			this->selected_spec = new_mat;
			this->build_material_dropdown();
		}
		ImGui::SameLine();
		if (ImGui::Button("Delete") && this->selected_spec != nullptr) {
			manager.delete_material(this->selected_spec->name);
			this->selected_spec = nullptr;
			this->build_material_dropdown();
		}

		if (this->material_dropdown.has_value())
			material_dropdown.value().render();

		ImGui::Separator();

		// Render Material edit options if there is a selected material specification
		if (this->selected_spec) {
			ImGui::ColorEdit4("Colour", (float*)&this->selected_spec->albedo_colour);

			if (ImGui::Button("Assign")) {
				auto material_option = manager.get_material(this->selected_spec);
				// Should be impossible
				assert(material_option.has_value());
				auto& material = material_option.value();

				auto material_operation = new AssignMaterialOperation(
					*geometry_editor.get_current_geometry().lock(),
					geometry_editor.get_selection(),
					material
				);
				geometry_editor.do_operation(material_operation);
			}
			manager.update_material(this->selected_spec);
		}

		ImGui::EndChild();
	}
};