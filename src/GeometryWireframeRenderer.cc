#include <GeometryWireframeRenderer.h>

#include <Engine.h>

void GeometryWireframeRenderer::set_edge_size(float size) {
    this->edge_renderer.set_line_width(size);
}

void GeometryWireframeRenderer::set_vertex_size(float size) {
    this->vertex_renderer.set_point_size(size);
}

void GeometryWireframeRenderer::render_wireframe(Camera& camera, std::shared_ptr<Geometry> geometry, SelectedGeometry& highlight_selection) {
	// If the geometry parameter is not our cached one we must build it
	if (this->wireframe_source_name != geometry->name) {
		GeometryWireframe new_wireframe = this->build_wireframe(geometry, highlight_selection);

		this->wireframe_source_name = geometry->name;
		this->cached_wireframe = new_wireframe;
	}

	// Ensure the transform up to date
	this->cached_wireframe.transform = geometry->transform;
	this->render_wireframe(camera, this->cached_wireframe);
}

void GeometryWireframeRenderer::render_wireframe(Camera& camera, GeometryWireframe& wireframe) {
	// Render all the vertices
	this->vertex_renderer.render_points(camera, wireframe.vertices, wireframe.transform);
	this->edge_renderer.render_lines(camera, wireframe.edges, wireframe.transform);
}

GeometryWireframe GeometryWireframeRenderer::build_wireframe(std::shared_ptr<Geometry> geometry, SelectedGeometry& highlight_selection) {
	// Collect all the vertices
	auto all_vertex_id = geometry->get_all_vertex_ids();
	std::vector<Point> points;
	for (int i = 0; i < all_vertex_id.size(); i++) {
		int current_vertex_id = all_vertex_id[i];
		Vector3 vertex_colour = { 0.0f, 0.0f, 0.0f };

		// Check if current vertex is selected
		if (highlight_selection.selected_vertices.has_value()) {
			auto& selected_vertices = highlight_selection.selected_vertices.value();
			if (std::find(selected_vertices.begin(), selected_vertices.end(), current_vertex_id) != selected_vertices.end()) {
				vertex_colour = Vector3(1.0f, 0.4f, 0.0f);
			}
		}

		Vertex vertex = geometry->get_vertex(current_vertex_id);
		Point point = {
			vertex.position,
			vertex_colour
		};
		points.push_back(point);
	}

	// Collect all the edges
	std::vector<Line> edges;
	std::vector<std::set<int>> visited;
	for (int i = 0; i < all_vertex_id.size(); i++) {
		Vector3 edge_colour = { 0.2f, 0.2f, 0.2f };
		// Check every neighbour
		int current_vertex_id = all_vertex_id[i];
		auto& neighbour_ids = geometry->get_neighbours(current_vertex_id);
		for (int id : neighbour_ids) {
			// If we havent visited this pair yet
			if (std::find(visited.begin(), visited.end(), std::set<int>({ current_vertex_id, i })) == visited.end()) {
				Vertex v1 = geometry->get_vertex(i);
				Vertex v2 = geometry->get_vertex(id);
				Line edge = {
					v1.position,
					v2.position,
					edge_colour,
				};
				edges.push_back(edge);
			}
		}
	}

	GeometryWireframe wireframe{
		points, edges, geometry->transform
	};

	return wireframe;
}