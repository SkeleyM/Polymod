#include <Ui/GeometryEditor/SideWindow.h>
#include <GeometryManager.h>

#include <Engine.h>

void SideWindow::render(GeometryEditor& geometry_editor, GeometryManager& geometry_manager, Polymodel::MaterialManager& material_manager) {
	 auto window_size = Engine::get_instance()->get_window_size();
	 constexpr float top_offset = 20.0f;
	 const Vector2 size = { 250, window_size.y - top_offset };
	 ImVec2 pos = { window_size.x - size.x, top_offset };

	 ImGui::SetNextWindowPos({ pos });
	 ImGui::SetNextWindowSize({ size.x, size.y }, ImGuiCond_Once);
	 ImGui::Begin("SideWindow", nullptr);
	 scene_tree.render();
	 properties_window.render(geometry_editor, geometry_manager, material_manager);
	 ImGui::End();
}