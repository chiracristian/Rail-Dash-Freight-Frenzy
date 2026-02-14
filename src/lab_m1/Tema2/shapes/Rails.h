#pragma once

#include "BasicShape.h"
#include <glm/vec3.hpp>

#include "../level/Level.h"
#include "TrainPart.h"

constexpr float TILE_LENGTH = TRAIN_PART_LENGTH;
enum class TileType;

enum class RailOrientation {
	NONE = 0,
	NORTH = 1 << 0, // towards -Z
	SOUTH = 1 << 1, // towards +Z
	EAST = 1 << 2,  // towards +X
	WEST = 1 << 3   // towards -X
};

constexpr inline RailOrientation operator|(RailOrientation lhs, RailOrientation rhs) {
	return static_cast<RailOrientation>(
		static_cast<std::underlying_type_t<RailOrientation>>(lhs) |
		static_cast<std::underlying_type_t<RailOrientation>>(rhs)
	);
}

constexpr inline RailOrientation operator&(RailOrientation lhs, RailOrientation rhs) {
	return static_cast<RailOrientation>(
		static_cast<std::underlying_type_t<RailOrientation>>(lhs) &
		static_cast<std::underlying_type_t<RailOrientation>>(rhs)
	);
}

constexpr RailOrientation RAIL_NORTH_SOUTH = RailOrientation::NORTH | RailOrientation::SOUTH;
constexpr RailOrientation RAIL_EAST_WEST = RailOrientation::EAST | RailOrientation::WEST;
constexpr RailOrientation RAIL_NORTH_EAST = RailOrientation::NORTH | RailOrientation::EAST;
constexpr RailOrientation RAIL_NORTH_WEST = RailOrientation::NORTH | RailOrientation::WEST;
constexpr RailOrientation RAIL_SOUTH_EAST = RailOrientation::SOUTH | RailOrientation::EAST;
constexpr RailOrientation RAIL_SOUTH_WEST = RailOrientation::SOUTH | RailOrientation::WEST;
constexpr RailOrientation RAIL_INTERSECTION = RailOrientation::NORTH | RailOrientation::SOUTH
										| RailOrientation::EAST | RailOrientation::WEST;
constexpr RailOrientation RAIL_T_NORTH_SOUTH_EAST = RailOrientation::NORTH | RailOrientation::SOUTH
												| RailOrientation::EAST;
constexpr RailOrientation RAIL_T_NORTH_SOUTH_WEST = RailOrientation::NORTH | RailOrientation::SOUTH
												| RailOrientation::WEST;
constexpr RailOrientation RAIL_T_EAST_WEST_NORTH = RailOrientation::EAST | RailOrientation::WEST
												| RailOrientation::NORTH;
constexpr RailOrientation RAIL_T_EAST_WEST_SOUTH = RailOrientation::EAST | RailOrientation::WEST
												| RailOrientation::SOUTH;

constexpr glm::vec3 RAIL_COLOR = { 0.4f, 0.2f, 0.1f };
constexpr glm::vec3 CROSSTIE_COLOR = { 0.8f, 0.4f, 0.2f };
constexpr float RAIL_WIDTH = WHEEL_THICKNESS / 2.f;
constexpr float RAIL_HEIGHT = 0.1f * TRAIN_PART_HEIGHT;
constexpr float CROSSTIE_WIDTH = TILE_LENGTH / 2.f - RAIL_WIDTH;
constexpr float CROSSTIE_DEPTH = 2.f * RAIL_WIDTH;
constexpr float CROSSTIE_HEIGHT = 0.5f * RAIL_HEIGHT;

constexpr glm::vec3 BRIDGE_COLOR = { 0.6f, 0.6f, 0.7f };
constexpr float BRIDGE_BEAM_WIDTH = RAIL_WIDTH / 2.f;
constexpr float BRIDGE_BEAM_HEIGHT = RAIL_HEIGHT / 2.f;

constexpr glm::vec3 MOUNTAIN_STEPS_COLOR = { 0.3f, 0.2f, 0.1f };
constexpr float MOUNTAIN_STEPS_WIDTH = 2.f * RAIL_WIDTH;
constexpr float MOUNTAIN_STEPS_HEIGHT = RAIL_HEIGHT;
constexpr size_t MOUNTAIN_STEPS_COUNT = 4;
constexpr float RAIL_RISE_ABOVE_GROUND = RAIL_HEIGHT / 2.f + 0.1f;

// North-South rail
Shape3D straightSegment(bool hasCrossties);

// South-West rail
Shape3D curvedSegment(bool hasCrosstie, unsigned curveEdgeCount = DEFAULT_VERTEX_COUNT);

// North-South-West rail
Shape3D ThreeWaySegment();

// 4-way intersection
Shape3D FourWaySegment();

// Bridge
Shape3D BridgeSegment();

// Mountain
Shape3D MountainSegment();

Shape3D getCorrespondingRail(RailOrientation orientation, TileType type);