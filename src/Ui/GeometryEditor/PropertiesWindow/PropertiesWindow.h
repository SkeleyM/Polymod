#pragma once

#include <Ui/GeometryEditor/PropertiesWindow/PropertiesPanel.h>
#include <Ui/GeometryEditor/PropertiesWindow/MaterialPanel.h>

enum class CurrentPanel {
	PROPERTIES_PANEL,
	MATERIAL_PANEL,
};

struct PropertiesWindow {
	PropertiesPanel properties_panel;
	MaterialPanel material_panel;

	CurrentPanel current_panel{ CurrentPanel::PROPERTIES_PANEL };

	void render(GeometryEditor& geometry_editor, GeometryManager& geometry_manager, Polymodel::MaterialManager& material_manager) {
		ImGui::BeginChild("PropertiesWindow");

		if (ImGui::Button("Properties"))
			this->current_panel = CurrentPanel::PROPERTIES_PANEL;
		ImGui::SameLine();
		if (ImGui::Button("Materials"))
			this->current_panel = CurrentPanel::MATERIAL_PANEL;

		switch (this->current_panel) {
		case(CurrentPanel::PROPERTIES_PANEL): {
			properties_panel.render(geometry_manager);
			break;
		}
		case(CurrentPanel::MATERIAL_PANEL): {
			material_panel.render(geometry_editor, material_manager);
			break;
		}
		}

		ImGui::EndChild();
	}
};