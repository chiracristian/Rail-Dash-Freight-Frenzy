#include "Wheel.h"

Wheel::Wheel(Mesh* mesh)
	: Entity(mesh)
{
	rotationAroundAxle = 0.f;
}

void Wheel::setRotation(const Rotation& rotation)
{
	Entity::setRotation(Rotation(rotationAroundAxle, 0.f, 0.f));
	rotate(rotation);
}

void Wheel::setRotationAroundAxle(float angle)
{
	rotationAroundAxle = angle;
}
