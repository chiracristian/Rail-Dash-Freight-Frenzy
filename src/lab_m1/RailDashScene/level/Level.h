#pragma once

#include <deque>
#include <string>
#include "../Transform3D.h"
#include "../Array2D.h"
#include "../shapes/Shape3D.h"
#include "../train/TrainUnit.h"
#include "../shapes/Rails.h"

enum class RailOrientation;

constexpr glm::vec3 GRASS_COLOR = { 0.1f, 0.8f, 0.1f };
constexpr glm::vec3 WATER_COLOR = { 0.1f, 0.1f, 0.9f };
constexpr glm::vec3 MOUNTAIN_COLOR = { 0.5f, 0.4f, 0.3f };

enum class TileType {
	GRASS = 1,
	WATER = 2,
	MOUNTAIN = 3
};

enum class TrainDirection {
	NORTH = 0,
	SOUTH = 1,
	EAST = 2,
	WEST = 3
};

enum class TrainTurn {
	STRAIGHT = 0,
	LEFT = 1,
	RIGHT = 2
};

struct Tile {
	TileType type;
	RailOrientation rail;
	Rotation rotation;
	glm::vec3 center;
	glm::vec3 forward;
	glm::vec3 right;
	glm::vec3 up;
};

struct InterpolationState {
	glm::vec3 position;
	Rotation rotation;
	TrainDirection direction;
};

enum class Resource {
	WOOD = 0,
	GOLD = 1,
	RUBY = 2
};

struct Station {
	size_t row;
	size_t col;
};

class Level
{
public:
	Level();
	~Level();

	bool load(const std::string& filename);
	size_t getRows();
	size_t getColumns();

	void update(float deltaTime, float speed);
	void setDesiredTurn(TrainTurn turn);
	InterpolationState getLocomotiveInterpolationState() const;
	InterpolationState getWagonInterpolationState() const;
	InterpolationState getMainStationInterpolationState() const;
	InterpolationState getResourceStationInterpolationState(Resource resource) const;

	Shape3D createGrassShape();
	Shape3D createWaterShape();
	Shape3D createMountainShape();
	Shape3D createRailShape();

	bool isNextToMainStation() const;
	bool isNextToResourceStation(Resource resource) const;

private:
	void computeTilesVectors();
	Shape3D createShapeByType(TileType type, const glm::vec3& color) const;

	glm::vec3 getKeyframePosition(size_t row, size_t col) const;
	Rotation getKeyframeRotation(size_t row, size_t col, TrainDirection direction) const;

	InterpolationState getInterpolationKeyframe(
		size_t row, 
		size_t col, 
		TrainDirection direction
	) const;

	InterpolationState getIntermediateState(
		InterpolationState current, 
		InterpolationState next, 
		float progressOffset
	) const;
	void computeNextInterpolationState();
	TrainDirection getDirectionForTurn(TrainDirection current, TrainTurn turn);
	
	size_t rows;
	size_t columns;
	Array2D<Tile>* tiles;
	Array2D<float>* elevations;

	size_t locomotiveRow;
	size_t locomotiveCol;

	TrainDirection currentDirection;
	TrainTurn desiredTurn;

	float interpolationProgress; // Ranges from 0.0 to 1.0
	InterpolationState previousState;
	InterpolationState currentState;
	InterpolationState nextState;

	Station mainStation;
	Station woodStation;
	Station goldStation;
	Station rubyStation;
	bool isLocomotiveNextTo(size_t row, size_t col) const;
};
