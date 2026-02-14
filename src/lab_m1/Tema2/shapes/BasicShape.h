#pragma once

#include "Shape3D.h"

constexpr size_t DEFAULT_VERTEX_COUNT = 20;

namespace BasicShape
{
	Shape3D flatRectangle(float width, float height, const glm::vec3& color);

	Shape3D slantedRectangle(
		const glm::vec3& bottomLeft,
		const glm::vec3& bottomRight,
		const glm::vec3& topRight,
		const glm::vec3& topLeft,
		const glm::vec3& color
	);

	Shape3D cuboid(
		float width, 
		float height, 
		float depth, 
		const glm::vec3& color
	);

	Shape3D circle(
		float radius,
		const glm::vec3& borderColor,
		const glm::vec3& centerColor,
		bool downNormal,
		unsigned edgeCount = DEFAULT_VERTEX_COUNT
	);

	Shape3D cylinder(
		float radius,
		float height,
		const glm::vec3& color,
		const glm::vec3& circlesCenterColor,
		unsigned circlesEdgeCount = DEFAULT_VERTEX_COUNT
	);

	Shape3D cone(
		float radius,
		float height,
		const glm::vec3& circleColor,
		const glm::vec3& sideColor,
		unsigned circlesEdgeCount = DEFAULT_VERTEX_COUNT
	);

	Shape3D squarePyramid(
		float sideLength,
		float height,
		const glm::vec3& baseColor,
		const glm::vec3& sideColor
	);

	Shape3D sphere(
		float radius,
		const glm::vec3& color,
		unsigned circlesEdgeCount = DEFAULT_VERTEX_COUNT
	);
}