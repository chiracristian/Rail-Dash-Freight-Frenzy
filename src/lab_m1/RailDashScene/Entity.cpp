#include "Entity.h"

Entity::Entity(Mesh* mesh)
	: mesh(mesh)
{
	position = glm::vec3(0.f);
	setRotation(Rotation(0.f, 0.f, 0.f));

	changesColorOverTime = 0;
	changeColorProgress = 0.f;
}

const Mesh* Entity::getMesh() const
{
	return mesh;
}

glm::vec3 Entity::getPosition() const
{
	return position;
}

void Entity::setPosition(const glm::vec3& position)
{
	this->position = position;
	updateModelMatrix();
}

void Entity::move(const glm::vec3& movementAmount)
{
	setPosition(position + movementAmount);
}

Rotation Entity::getRotation() const
{
	return rotation;
}

void Entity::setRotation(const Rotation& rotation)
{
	this->rotation = rotation;
	rotationMatrix = transform3D::rotate(rotation);
	updateModelMatrix();
}

void Entity::rotate(const Rotation& rotationAmount)
{
	setRotation(rotation + rotationAmount);
}

void Entity::setRotationMatrix(const glm::mat4& rotationMatrix)
{
	this->rotationMatrix = rotationMatrix;
	updateModelMatrix();
}

const glm::mat4& Entity::getModelMatrix() const
{
	return modelMatrix;
}

void Entity::updateModelMatrix()
{
	glm::mat4 translationMatrix = transform3D::translate(position);
	
	modelMatrix = translationMatrix * rotationMatrix;
}
