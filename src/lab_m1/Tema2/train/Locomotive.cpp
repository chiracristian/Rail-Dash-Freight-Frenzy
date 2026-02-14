#include "Locomotive.h"

constexpr size_t WHEELS_PER_SIDE = 8;

Locomotive::Locomotive(Mesh* mainPartMesh, Mesh* wheelMesh)
	: TrainUnit(mainPartMesh, wheelMesh)
{
	mainPart = new Entity(mainPartMesh);
	wheels.reserve(2 * WHEELS_PER_SIDE);
	for (size_t i = 0; i < 2 * WHEELS_PER_SIDE; i++) {
		wheels.push_back(new Entity(wheelMesh));
	}

	float leftX = -TRAIN_PART_WIDTH / 2.f + WHEEL_THICKNESS / 2.f;
	float rightX = TRAIN_PART_WIDTH / 2.f - WHEEL_THICKNESS / 2.f;
	float height = -PLATFORM_HEIGHT / 2.f - WHEEL_RADIUS;
	float initialZ = TRAIN_PART_LENGTH / 2.f - WHEEL_RADIUS;
	float perWheelZ = 2.f * WHEEL_RADIUS;

	wheelsOffsets.reserve(2 * WHEELS_PER_SIDE);
	for (size_t i = 0; i < WHEELS_PER_SIDE; i++) {
		float currentZ = initialZ - i * perWheelZ;
		wheelsOffsets.emplace_back(leftX, height, currentZ);
		wheelsOffsets.emplace_back(rightX, height, currentZ);
	}
}
