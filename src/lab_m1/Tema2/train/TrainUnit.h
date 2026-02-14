#pragma once

#include "../Transform3D.h"
#include "../shapes/TrainPart.h"
#include "../Entity.h"

class TrainUnit
{
public:
	const glm::vec3& getPosition() const;

	void setLightingData(const LightingData& lightingData);

	void setPosition(const glm::vec3& position);
	void move(const glm::vec3& movementAmount);

	void setRotation(const Rotation& rotation);
	void rotate(const Rotation& rotationAmount);

	void setAxleRotation(float angle);
	void rotateAxle(float amount);

	const Entity* getMainPart() const;
	const std::vector<Entity*>& getWheels() const;

	~TrainUnit();
protected:
	TrainUnit(Mesh* mainPartMesh, Mesh* wheelMesh);
	void updateParts();

	Mesh* mainPartMesh;
	Mesh* wheelMesh;

	Entity* mainPart;
	std::vector<Entity*> wheels;
	std::vector<glm::vec3> wheelsOffsets;

	glm::vec3 position;
	Rotation rotation;
	float axleRotation;
};
