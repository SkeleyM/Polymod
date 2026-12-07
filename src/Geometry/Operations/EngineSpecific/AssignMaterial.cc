#include <Geometry/Operations/EngineSpecific/AssignMaterial.h>

Geometry AssignMaterialOperation::do_operation() {
	Geometry new_geometry(this->input_geometry);

	// If there are NO selected faces then set all the faces to the new material
	if (!this->selection.selected_faces.has_value()) {
		for (Face& face : new_geometry.get_faces()) {
			face.material = this->material;
		}
		return new_geometry;
	}

	auto& faces_to_assign_material = this->selection.selected_faces.value();
	for (Face& face_ref : faces_to_assign_material) {
		auto& g_faces = new_geometry.get_faces();
		auto face = std::find(g_faces.begin(), g_faces.end(), face_ref);

		if (face != g_faces.end()) {
			face->material = this->material;
		}
	}

	return new_geometry;
}