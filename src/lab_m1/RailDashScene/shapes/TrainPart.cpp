#include "TrainPart.h"

#include <numbers>
#include "BasicShape.h"
#include "../Transform3D.h"

constexpr float RIGHT_ANGLE = std::numbers::pi / 2.f;

Shape3D trainLocomotive()
{
	Shape3D result;

	// Create the bottom platform
	Shape3D platform = BasicShape::cuboid(
		PLATFORM_WIDTH,
		PLATFORM_HEIGHT,
		PLATFORM_LENGTH,
		PLATFORM_COLOR
	);
	result.merge(platform);

	// Create the mechanic's cockpit
	Shape3D cockpit = BasicShape::cuboid(
		COCKPIT_WIDTH,
		COCKPIT_HEIGHT,
		COCKPIT_LENGTH,
		COCKPIT_COLOR
	);
	glm::vec3 cockpitPos = {
		0.f,
		PLATFORM_HEIGHT / 2.f + COCKPIT_HEIGHT / 2.f,
		PLATFORM_LENGTH / 2.f - COCKPIT_LENGTH / 2.f
	};
	cockpit.applyTransform(transform3D::translate(cockpitPos));
	result.merge(cockpit);

	glm::mat4 turnPitch = transform3D::rotate(RIGHT_ANGLE, 0.f, 0.f);

	// Create the engine cylinder
	float engineRadius = ENGINE_WIDTH / 2.f;
	Shape3D engine = BasicShape::cylinder(
		engineRadius,
		ENGINE_LENGTH,
		ENGINE_COLOR,
		ENGINE_COLOR
	);
	engine.applyTransform(turnPitch);
	glm::vec3 enginePos = {
		0.f,
		PLATFORM_HEIGHT / 2.f + engineRadius,
		PLATFORM_LENGTH / 2.f - COCKPIT_LENGTH - ENGINE_LENGTH / 2.f
	};
	engine.applyTransform(transform3D::translate(enginePos));
	result.merge(engine);

	// Create the tip in front of the engine
	float tipRadius = TIP_WIDTH / 2.f;
	Shape3D tip = BasicShape::cylinder(
		tipRadius,
		TIP_LENGTH,
		TIP_COLOR,
		TIP_COLOR
	);
	tip.applyTransform(turnPitch);
	glm::vec3 tipPos = {
		0.f,
		PLATFORM_HEIGHT / 2.f + engineRadius,
		PLATFORM_LENGTH / 2.f - COCKPIT_LENGTH - ENGINE_LENGTH - TIP_LENGTH / 2.f
	};
	tip.applyTransform(transform3D::translate(tipPos));
	result.merge(tip);

	return result;
}

Shape3D trainWagon()
{
	Shape3D result;

	// Create the bottom platform
	Shape3D platform = BasicShape::cuboid(
		PLATFORM_WIDTH,
		PLATFORM_HEIGHT,
		PLATFORM_LENGTH,
		PLATFORM_COLOR
	);
	result.merge(platform);

	// Create the cargo hold box
	Shape3D cargoHold = BasicShape::cuboid(
		WAGON_WIDTH,
		WAGON_HEIGHT,
		WAGON_LENGTH,
		WAGON_COLOR
	);
	glm::vec3 cargoHoldPos = {
		0.f,
		PLATFORM_HEIGHT / 2.f + WAGON_HEIGHT / 2.f,
		0.f
	};
	cargoHold.applyTransform(transform3D::translate(cargoHoldPos));
	result.merge(cargoHold);

	return result;
}

Shape3D trainWheel()
{
	Shape3D cylinder = BasicShape::cylinder(
		WHEEL_RADIUS,
		WHEEL_THICKNESS,
		WHEEL_COLOR,
		WHEEL_CAP_COLOR
	);
	cylinder.applyTransform(transform3D::rotate(0.f, 0.f, RIGHT_ANGLE));

	return cylinder;
}