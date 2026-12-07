#pragma once

#include <Geometry/Operations/AbstractGeometryOperation.h>
#include <Renderer/Material.h>

class AssignMaterialOperation : public AbstractGeometryOperation {
public:
	std::shared_ptr<Material> material;

	AssignMaterialOperation(Geometry input_geometry, SelectedGeometry selection, std::shared_ptr<Material> material)
		: AbstractGeometryOperation(input_geometry, selection) {
		this->material = material;
	}

	Geometry do_operation() override;

	void set_offset(std::shared_ptr<Material> material) {
		this->material = material;
	}
};