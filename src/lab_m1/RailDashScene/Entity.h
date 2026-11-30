#pragma once

#include "Transform3D.h"
#include <core/gpu/mesh.h>

struct LightingData {
	float kd;
	float ks;
	int shininess;
};

class Entity
{
public:
	Entity(Mesh* mesh);
	virtual ~Entity() = default;

	const Mesh* getMesh() const;

	glm::vec3 getPosition() const;
	void setPosition(const glm::vec3& position);
	void move(const glm::vec3& movementAmount);

	Rotation getRotation() const;
	virtual void setRotation(const Rotation& rotation);
	void rotate(const Rotation& rotationAmount);
	void setRotationMatrix(const glm::mat4& rotationMatrix);

	const glm::mat4& getModelMatrix() const;

	int changesColorOverTime;
	float changeColorProgress;
	LightingData lightingData;
protected:
	const Mesh* mesh;

	glm::vec3 position;
	Rotation rotation;
	glm::mat4 rotationMatrix;

	void updateModelMatrix();
	glm::mat4 modelMatrix;
};
