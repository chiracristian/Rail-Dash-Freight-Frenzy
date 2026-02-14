#pragma once

#include <vector>
#include "core/gpu/mesh.h"

class Shape3D
{
public:
	Shape3D();

	Shape3D(
		const std::vector<VertexFormat>& vertices,
		const std::vector<unsigned>& indices
	);

	void applyTransform(const glm::mat4& transform);

	void merge(const Shape3D& shape);

	Mesh* convertToMesh(const std::string& name);

private:
	std::vector<VertexFormat> vertices;
	std::vector<unsigned> indices;
};
