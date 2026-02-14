#pragma once

#include "../Entity.h"

class Wheel : public Entity {
public:
	Wheel(Mesh* mesh);

	void setRotation(const Rotation& rotation) override;
	void setRotationAroundAxle(float angle);
private:
	float rotationAroundAxle;
};