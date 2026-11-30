#include "Shape3D.h"

Shape3D::Shape3D()
{

}

Shape3D::Shape3D(
	const std::vector<VertexFormat>& vertices, 
	const std::vector<unsigned>& indices)
	: vertices(vertices), indices(indices)
{

}

void Shape3D::applyTransform(const glm::mat4& transform)
{
	for (VertexFormat& vertex : vertices) {
		// Tranform the positions (including translations)
		glm::vec4 transformedPos = glm::vec4(vertex.position, 1.f);
		transformedPos = transform * transformedPos;
		vertex.position = glm::vec3(transformedPos);

		// Transform the normals (without translations)
		glm::vec4 transformedNormal = glm::vec4(vertex.normal, 0.f);
		transformedNormal = transform * transformedNormal;
		transformedNormal = glm::normalize(transformedNormal);
		vertex.normal = glm::vec3(transformedNormal);
	}
}

void Shape3D::merge(const Shape3D& shape)
{
	unsigned addedIndicesOffset = vertices.size();

	for (const VertexFormat& vertex : shape.vertices) {
		vertices.push_back(vertex);
	}

	for (unsigned index : shape.indices) {
		indices.push_back(addedIndicesOffset + index);
	}
}

Mesh* Shape3D::convertToMesh(const std::string& name)
{
	Mesh* mesh = new Mesh(name);

	mesh->SetDrawMode(GL_TRIANGLES);
	mesh->InitFromData(vertices, indices);

	return mesh;
}
