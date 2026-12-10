#pragma once
#include <Renderer/PointRenderer.h>
#include <Renderer/LineRenderer.h>

#include <Geometry/Geometry.h>

#include <unordered_map>
#include <memory>
#include <vector>

struct Camera;

typedef struct GeometryWireframe {
    std::vector<Point> vertices;
    std::vector<Line> edges;
    Transform transform;
} GeometryWireframe;

class GeometryWireframeRenderer {
private:
    LineRenderer edge_renderer;
    PointRenderer vertex_renderer;

    // To avoid rebuilding the wireframe each render
    std::string wireframe_source_name;
    GeometryWireframe cached_wireframe;
public:
    void set_edge_size(float size);
    void set_vertex_size(float size);
    void render_wireframe(Camera& camera, std::shared_ptr<Geometry> geometry, SelectedGeometry& highlight_selection);
    void render_wireframe(Camera& camera, GeometryWireframe& wireframe);
    GeometryWireframe build_wireframe(std::shared_ptr<Geometry> source, SelectedGeometry& highlight_selection);
};