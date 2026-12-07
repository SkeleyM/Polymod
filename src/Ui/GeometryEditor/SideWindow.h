#pragma once

#include <Ui/GeometryEditor/PropertiesWindow/PropertiesWindow.h>
#include <Ui/GeometryEditor/SceneTree.h>

struct SideWindow {
	PropertiesWindow properties_window;
	SceneTree scene_tree;

	void render(GeometryEditor& geometry_editor, GeometryManager& geometry_manager, Polymodel::MaterialManager& material_manager);
};