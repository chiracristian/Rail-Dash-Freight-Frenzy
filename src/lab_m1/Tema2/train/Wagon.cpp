#include "Wagon.h"

constexpr size_t WHEEL_COUNT = 4;

Wagon::Wagon(Mesh* mainPartMesh, Mesh* wheelMesh)
	: TrainUnit(mainPartMesh, wheelMesh)
{
	mainPart = new Entity(mainPartMesh);

	wheels.reserve(WHEEL_COUNT);
	for (size_t i = 0; i < WHEEL_COUNT; ++i) {
		wheels.push_back(new Entity(wheelMesh));
	}

	float leftX = -TRAIN_PART_WIDTH / 2.f + WHEEL_THICKNESS / 2.f;
	float rightX = TRAIN_PART_WIDTH / 2.f - WHEEL_THICKNESS / 2.f;
	float height = -PLATFORM_HEIGHT / 2.f - WHEEL_RADIUS;
	float frontZ = -TRAIN_PART_LENGTH / 2.f + WHEEL_RADIUS;
	float backZ = TRAIN_PART_LENGTH / 2.f - WHEEL_RADIUS;

	wheelsOffsets.reserve(WHEEL_COUNT);
	wheelsOffsets.emplace_back(leftX, height, backZ); // left back
	wheelsOffsets.emplace_back(rightX, height, backZ); // right back
	wheelsOffsets.emplace_back(leftX, height, frontZ); // left front
	wheelsOffsets.emplace_back(rightX, height, frontZ); // right front
}
