#include "BasicShape.h"
#include "../Transform3D.h"
#include <numbers>

constexpr glm::vec3 NORMAL_FRONT = { 0.f, 0.f, 1.f };
constexpr glm::vec3 NORMAL_BACK = { 0.f, 0.f, -1.f };

constexpr glm::vec3 NORMAL_LEFT = { -1.f, 0.f, 0.f };
constexpr glm::vec3 NORMAL_RIGHT = { 1.f, 0.f, 0.f };

constexpr glm::vec3 NORMAL_UP = { 0.f, 1.f, 0.f };
constexpr glm::vec3 NORMAL_DOWN = { 0.f, -1.f, 0.f };

constexpr float PYRAMID_ROTATION = std::numbers::pi / 4.f;

Shape3D BasicShape::flatRectangle(float width, float height, const glm::vec3& color)
{
    // Half dimensions
    float halfWidth = width / 2.f;
    float halfHeight = height / 2.f;

    // Corners
    glm::vec3 bottomLeft = { -halfWidth, 0.f, halfHeight };
    glm::vec3 bottomRight = { halfWidth, 0.f, halfHeight };;
    glm::vec3 topRight = { halfWidth, 0.f, -halfHeight };
    glm::vec3 topLeft = { -halfWidth, 0.f, -halfHeight };

    std::vector<VertexFormat> vertices = {
        VertexFormat(bottomLeft, color, NORMAL_UP), // 0
        VertexFormat(bottomRight, color, NORMAL_UP), // 1
        VertexFormat(topRight, color, NORMAL_UP), // 2
        VertexFormat(topLeft, color, NORMAL_UP) // 3
    };

    std::vector<unsigned> indices = {
        0, 1, 2, // bottom-right triangle
        2, 3, 0  // top-left triangle
    };

    return Shape3D(vertices, indices);
}

Shape3D BasicShape::slantedRectangle(
    const glm::vec3& bottomLeft, 
    const glm::vec3& bottomRight,
    const glm::vec3& topRight, 
    const glm::vec3& topLeft, 
    const glm::vec3& color)
{
    glm::vec3 forward = topLeft - bottomLeft;
    glm::vec3 right = bottomRight - bottomLeft;

    glm::vec3 normal = glm::normalize(glm::cross(forward, right));

    std::vector<VertexFormat> vertices = {
        VertexFormat(bottomLeft, color, normal), // 0
        VertexFormat(bottomRight, color, normal), // 1
        VertexFormat(topRight, color, normal), // 2
        VertexFormat(topLeft, color, normal) // 3
    };

    std::vector<unsigned> indices = {
        2, 1, 0, // bottom-right triangle
        0, 3, 2  // top-left triangle
    };

    return Shape3D(vertices, indices);
}

Shape3D BasicShape::cuboid(
    float width, 
    float height, 
    float depth, 
    const glm::vec3& color)
{
    // Half dimensions
    float halfWidth = width / 2.f;
    float halfHeight = height / 2.f;
    float halfDepth = depth / 2.f;

    // Front face corners
    glm::vec3 bottomLeftFront = { -halfWidth, -halfHeight, halfDepth };
    glm::vec3 bottomRightFront = { halfWidth, -halfHeight, halfDepth };
    glm::vec3 topRightFront = { halfWidth, halfHeight, halfDepth };
    glm::vec3 topLeftFront = { -halfWidth, halfHeight, halfDepth };

    // Back face corners
    glm::vec3 bottomLeftBack = { -halfWidth, -halfHeight, -halfDepth };
    glm::vec3 bottomRightBack = { halfWidth, -halfHeight, -halfDepth };
    glm::vec3 topRightBack = { halfWidth, halfHeight, -halfDepth };
    glm::vec3 topLeftBack = { -halfWidth, halfHeight, -halfDepth };

    std::vector<VertexFormat> vertices = {
        // Front face
        VertexFormat(bottomLeftFront, color, NORMAL_FRONT), // 0
        VertexFormat(bottomRightFront, color, NORMAL_FRONT), // 1
        VertexFormat(topRightFront, color, NORMAL_FRONT), // 2
        VertexFormat(topLeftFront, color, NORMAL_FRONT), // 3

        // Back face
        VertexFormat(bottomRightBack, color, NORMAL_BACK), // 4
        VertexFormat(bottomLeftBack, color, NORMAL_BACK), // 5
        VertexFormat(topLeftBack, color, NORMAL_BACK), // 6
        VertexFormat(topRightBack, color, NORMAL_BACK), // 7

        // Left face
        VertexFormat(bottomLeftBack, color, NORMAL_LEFT), // 8
        VertexFormat(bottomLeftFront, color, NORMAL_LEFT), // 9
        VertexFormat(topLeftFront, color, NORMAL_LEFT), // 10
        VertexFormat(topLeftBack, color, NORMAL_LEFT), // 11

        // Right face
        VertexFormat(bottomRightFront, color, NORMAL_RIGHT), // 12
        VertexFormat(bottomRightBack, color, NORMAL_RIGHT), // 13
        VertexFormat(topRightBack, color, NORMAL_RIGHT), // 14
        VertexFormat(topRightFront, color, NORMAL_RIGHT), // 15

        // Up face
        VertexFormat(topLeftFront, color, NORMAL_UP), // 16
        VertexFormat(topRightFront, color, NORMAL_UP), // 17
        VertexFormat(topRightBack, color, NORMAL_UP), // 18
        VertexFormat(topLeftBack, color, NORMAL_UP), // 19

        // Down face
        VertexFormat(bottomLeftBack, color, NORMAL_DOWN), // 20
        VertexFormat(bottomRightBack, color, NORMAL_DOWN), // 21
        VertexFormat(bottomRightFront, color, NORMAL_DOWN), // 22
        VertexFormat(bottomLeftFront, color, NORMAL_DOWN) // 23
    };

    // Build the indices vector
    constexpr unsigned FACE_COUNT = 6;
    std::vector<unsigned> indices;
    indices.reserve(FACE_COUNT * 6);

    // Add each face
    for (unsigned i = 0; i < FACE_COUNT; i++) {
        unsigned currentFaceStartIndex = 4 * i;

        // Add the bottom-right triangle
        indices.push_back(currentFaceStartIndex);
        indices.push_back(currentFaceStartIndex + 1);
        indices.push_back(currentFaceStartIndex + 2);

        // Add the top-left triangle
        indices.push_back(currentFaceStartIndex + 2);
        indices.push_back(currentFaceStartIndex + 3);
        indices.push_back(currentFaceStartIndex);
    }

    return Shape3D(vertices, indices);
}

static std::vector<float> computeCircleAngles(unsigned edgeCount, bool downNormal)
{
    // Compute the angles where we'll consider vertices of the circle
    std::vector<float> circleAngles;
    circleAngles.reserve(edgeCount);

    if (downNormal) {
        for (unsigned i = 0; i < edgeCount; i++) {
            circleAngles.push_back(i * FULL_CIRCLE / edgeCount);
        }
    }
    else {
        for (unsigned i = edgeCount; i-- > 0; ) {
            circleAngles.push_back(i * FULL_CIRCLE / edgeCount);
        }
    }

    return circleAngles;
}

Shape3D BasicShape::circle(
    float radius, 
    const glm::vec3& borderColor, 
    const glm::vec3& centerColor,
    bool downNormal,
    unsigned edgeCount)
{
    // Check edge count
    if (edgeCount < 3) {
        throw std::invalid_argument(
            "A circle approximation must have at least 3 edges"
        );
    }
    
    // Compute angles
    std::vector<float> circleAngles = computeCircleAngles(edgeCount, downNormal);

    // Orient the normals
    glm::vec3 normal;
    if (downNormal) {
        normal = NORMAL_DOWN;
    }
    else {
        normal = NORMAL_UP;
    }

    // Add the vertices (1 for the center, one for each edge)
    std::vector<VertexFormat> vertices;
    vertices.reserve(1 + edgeCount);

    // Add the center vertex
    vertices.emplace_back(glm::vec3(0.f, 0.f, 0.f), centerColor, normal);

    // Add the edge vertices
    for (unsigned i = 0; i < edgeCount; i++) {
        float x = radius * std::cos(circleAngles[i]);
        float z = radius * std::sin(circleAngles[i]);

        if (i % 2 == 0) {
            vertices.emplace_back(glm::vec3(x, 0.f, z), borderColor, normal);
        }
        else {
            vertices.emplace_back(glm::vec3(x, 0.f, z), centerColor, normal);
        }
        
    }

    // Add the indices of the triangles (one triangle per edge)
    std::vector<unsigned> indices;
    indices.reserve(3 * edgeCount);

    // Add the triangles
    for (unsigned i = 1; i < edgeCount; i++) {
        indices.push_back(0); // center
        indices.push_back(i); // current point
        indices.push_back(i + 1); // next point
    }
    // Add the last triangle
    indices.push_back(0);
    indices.push_back(edgeCount);
    indices.push_back(1);

    return Shape3D(vertices, indices);
}

Shape3D BasicShape::cylinder(
    float radius, 
    float height, 
    const glm::vec3& color,
    const glm::vec3& circlesCenterColor,
    unsigned circlesEdgeCount)
{
    float halfHeight = height / 2.f;
    std::vector<float> sideSurfaceAngles = computeCircleAngles(circlesEdgeCount, false);

    // Build the side surface (a rectangle for each edge)

    // Put the vertices of the rectangles (on the bottom and top circles)
    std::vector<VertexFormat> vertices;
    vertices.reserve(4 * circlesEdgeCount);

    for (unsigned i = 0; i < circlesEdgeCount; i++) {
        float cosine = std::cos(sideSurfaceAngles[i]);
        float sine = std::sin(sideSurfaceAngles[i]);

        float x = radius * cosine;
        float z = radius * sine;
        glm::vec3 normal = { cosine, 0.f, sine };

        // Give the cylinder a stripes effect
        if (i % 2 == 0) {
            vertices.emplace_back(glm::vec3(x, -halfHeight, z), color, normal);
            vertices.emplace_back(glm::vec3(x, halfHeight, z), color, normal);
        }
        else {
            vertices.emplace_back(glm::vec3(x, -halfHeight, z), circlesCenterColor, normal);
            vertices.emplace_back(glm::vec3(x, halfHeight, z), circlesCenterColor, normal);
        }
        
    }

    // Place the indices of the side rectangles
    std::vector<unsigned> indices;
    indices.reserve(6 * circlesEdgeCount);

    for (unsigned i = 0; i < circlesEdgeCount - 1; i++) {
        unsigned currentFaceStartIndex = 2 * i;
        unsigned nextFaceStartIndex = 2 * (i + 1);

        // Add the bottom-right triangle
        indices.push_back(currentFaceStartIndex);
        indices.push_back(nextFaceStartIndex);
        indices.push_back(nextFaceStartIndex + 1);

        // Add the top-left triangle
        indices.push_back(nextFaceStartIndex + 1);
        indices.push_back(currentFaceStartIndex + 1);
        indices.push_back(currentFaceStartIndex);
    }
    // Put the last face
    unsigned currentFaceStartIndex = 2 * (circlesEdgeCount - 1);
    unsigned nextFaceStartIndex = 0;

    // Add the last bottom-right triangle
    indices.push_back(currentFaceStartIndex);
    indices.push_back(nextFaceStartIndex);
    indices.push_back(nextFaceStartIndex + 1);

    // Add the last top-left triangle
    indices.push_back(nextFaceStartIndex + 1);
    indices.push_back(currentFaceStartIndex + 1);
    indices.push_back(currentFaceStartIndex);

    Shape3D sideSurface = Shape3D(vertices, indices);

    // Build the circles
    Shape3D topCircle = circle(radius, color, circlesCenterColor, false, circlesEdgeCount);
    topCircle.applyTransform(transform3D::translate(0.f, halfHeight, 0.f));

    Shape3D bottomCircle = circle(radius, color, circlesCenterColor, true, circlesEdgeCount);
    bottomCircle.applyTransform(transform3D::translate(0.f, -halfHeight, 0.f));

    // Merge the surfaces to make a cylinder
    sideSurface.merge(bottomCircle);
    sideSurface.merge(topCircle);
    return sideSurface;
}

Shape3D BasicShape::cone(
    float radius, 
    float height, 
    const glm::vec3& circleColor, 
    const glm::vec3& sideColor, 
    unsigned circlesEdgeCount)
{
    std::vector<float> circlesAngles = computeCircleAngles(circlesEdgeCount, false);
    float slantHeight = std::sqrt(radius * radius + height * height);
    float openingSine = radius / slantHeight;
    float openingCosine = height / slantHeight;

    // Build the side surface (a triangle for each side)

    std::vector<VertexFormat> vertices;
    vertices.reserve(2 * circlesEdgeCount);

    for (unsigned i = 0; i < circlesEdgeCount; i++) {
        float circleCosine = std::cos(circlesAngles[i]);
        float circleSine = std::sin(circlesAngles[i]);
        glm::vec3 normal = {
            circleCosine * openingCosine,
            openingSine,
            circleSine * openingCosine
        };

        // Bottom point (on circle)
        float x = radius * circleCosine;
        float z = radius * circleSine;
        vertices.emplace_back(glm::vec3(x, 0.f, z), sideColor, normal);

        // Top point (the apex)
        vertices.emplace_back(glm::vec3(0.f, height, 0.f), sideColor, normal);
    }

    // Put the indices of the side triangles
    std::vector<unsigned> indices;
    indices.reserve(3 * circlesEdgeCount);

    // Put each triangular face
    for (unsigned i = 0; i < circlesEdgeCount - 1; i++) {
        indices.push_back(2 * i);
        indices.push_back(2 * i + 2);
        indices.push_back(2 * i + 1);
    }
    // Put the last face
    indices.push_back(2 * (circlesEdgeCount - 1));
    indices.push_back(0);
    indices.push_back(2 * (circlesEdgeCount - 1) + 1);

    Shape3D sideSurface = Shape3D(vertices, indices);

    // Build the bottom circle
    Shape3D bottomCircle = circle(radius, circleColor, circleColor, true, circlesEdgeCount);

    // Merge the surfaces to make a cone
    sideSurface.merge(bottomCircle);
    return sideSurface;
}

Shape3D BasicShape::squarePyramid(
    float sideLength, 
    float height, 
    const glm::vec3& baseColor, 
    const glm::vec3& sideColor)
{
    constexpr unsigned SQUARE_PYRAMID_EDGES = 4;

    float radius = sideLength * std::numbers::sqrt2 / 2.f;
    Shape3D result = cone(radius, height, baseColor, sideColor, SQUARE_PYRAMID_EDGES);
    result.applyTransform(transform3D::rotate(0.f, PYRAMID_ROTATION, 0.f));

    return result;
}

Shape3D BasicShape::sphere(
    float radius,
    const glm::vec3& color,
    unsigned circlesEdgeCount)
{
    // Check edge count
    if (circlesEdgeCount < 3) {
        throw std::invalid_argument(
            "A sphere approximation must have at least 3 edges"
        );
    }

    // Use consistent naming for clarity
    unsigned stackCount = circlesEdgeCount;
    unsigned sectorCount = circlesEdgeCount;

    // Add the vertices (one for each stack and sector intersection)
    std::vector<VertexFormat> vertices;
    vertices.reserve((stackCount + 1) * (sectorCount + 1));

    // Build the vertices
    for (unsigned i = 0; i <= stackCount; i++) {
        // Vertical angle from top (PI/2) to bottom (-PI/2)
        float stackAngle = std::numbers::pi / 2.f - (i * std::numbers::pi / stackCount);

        float xzProjection = radius * std::cos(stackAngle);
        float y = radius * std::sin(stackAngle);

        for (unsigned j = 0; j <= sectorCount; j++) {
            // Horizontal angle from 0 to 2*PI
            float sectorAngle = j * (2.f * std::numbers::pi / sectorCount);

            float x = xzProjection * std::cos(sectorAngle);
            float z = xzProjection * std::sin(sectorAngle);

            glm::vec3 position = { x, y, z };
            glm::vec3 normal = glm::normalize(position);

            vertices.emplace_back(position, color, normal);
        }
    }

    // Build the indices
    std::vector<unsigned> indices;
    indices.reserve(stackCount * sectorCount * 6);

    for (unsigned i = 0; i < stackCount; i++) {
        // Start indices for the current and next rings
        unsigned currentStackStartIndex = i * (sectorCount + 1);
        unsigned nextStackStartIndex = (i + 1) * (sectorCount + 1);

        for (unsigned j = 0; j < sectorCount; j++) {
            // First triangle (bottom-left)
            if (i != 0) {
                indices.push_back(currentStackStartIndex);
                indices.push_back(nextStackStartIndex);
                indices.push_back(currentStackStartIndex + 1);
            }

            // Second triangle (top-right)
            if (i != (stackCount - 1)) {
                indices.push_back(currentStackStartIndex + 1);
                indices.push_back(nextStackStartIndex);
                indices.push_back(nextStackStartIndex + 1);
            }

            currentStackStartIndex++;
            nextStackStartIndex++;
        }
    }

    return Shape3D(vertices, indices);
}