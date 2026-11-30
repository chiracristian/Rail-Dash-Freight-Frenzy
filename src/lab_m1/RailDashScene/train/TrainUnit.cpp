#include "TrainUnit.h"

TrainUnit::TrainUnit(Mesh* mainPartMesh, Mesh* wheelMesh)
{
	this->mainPart = nullptr;
    this->mainPartMesh = mainPartMesh;
    this->wheelMesh = wheelMesh;
	this->position = { 0.f, 0.f, 0.f };
	this->rotation = { 0.f, 0.f, 0.f };
	this->axleRotation = 0.f;
}

void TrainUnit::updateParts()
{
	mainPart->setPosition(position);
	mainPart->setRotation(rotation);

	glm::mat4 mainPartRotationMatrix = transform3D::rotate(rotation);
	glm::mat4 axleRotationMatrix = transform3D::rotate(axleRotation, 0.f, 0.f);
	glm::mat4 combinedWheelMatrix = mainPartRotationMatrix * axleRotationMatrix;

	for (size_t i = 0; i < wheels.size(); i++) {
		glm::vec3 rotatedOffset = glm::vec3(
			mainPartRotationMatrix * glm::vec4(wheelsOffsets[i], 1.0f)
		);

		wheels[i]->setPosition(position + rotatedOffset);
		wheels[i]->setRotationMatrix(combinedWheelMatrix);
	}
}

const glm::vec3& TrainUnit::getPosition() const
{
    return position;
}

void TrainUnit::setLightingData(const LightingData& lightingData)
{
	mainPart->lightingData = lightingData;
	for (Entity* wheel : wheels) {
		wheel->lightingData = lightingData;
	}
}

void TrainUnit::setPosition(const glm::vec3& position)
{
	this->position = position;
	updateParts();
}

void TrainUnit::move(const glm::vec3& movementAmount)
{
	setPosition(position + movementAmount);
}

void TrainUnit::setRotation(const Rotation& rotation)
{
	this->rotation = rotation;
	updateParts();
}

void TrainUnit::rotate(const Rotation& rotationAmount)
{
    setRotation(rotation + rotationAmount);
}

void TrainUnit::setAxleRotation(float angle)
{
	axleRotation = std::fmod(angle, FULL_CIRCLE);
	updateParts();
}

void TrainUnit::rotateAxle(float amount)
{
	setAxleRotation(axleRotation + amount);
}

const Entity* TrainUnit::getMainPart() const
{
    return mainPart;
}

const std::vector<Entity*>& TrainUnit::getWheels() const
{
    return wheels;
}

TrainUnit::~TrainUnit()
{
    delete mainPart;

    for (Entity* wheel : wheels) {
        delete wheel;
    }
}
