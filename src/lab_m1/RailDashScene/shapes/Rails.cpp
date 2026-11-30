#include "Rails.h"
#include "BasicShape.h"

constexpr float HALF_TURN_ANGLE = std::numbers::pi / 4.f;
constexpr float TURN_ANGLE = std::numbers::pi / 2.f;
constexpr float DOUBLE_TURN_ANGLE = std::numbers::pi;

Shape3D straightSegment(bool hasCrossties)
{
	Shape3D result;

	float railPos = TILE_LENGTH / 4.f;

	Shape3D rail = BasicShape::cuboid(
		RAIL_WIDTH,
		RAIL_HEIGHT,
		TILE_LENGTH,
		RAIL_COLOR
	);

	// Left rail
	Shape3D leftRail = rail;
	leftRail.applyTransform(
		transform3D::translate(glm::vec3(-railPos, 0.f, 0.f))
	);
	result.merge(leftRail);

	// Right rail
	Shape3D rightRail = rail;
	rightRail.applyTransform(
		transform3D::translate(glm::vec3(railPos, 0.f, 0.f))
	);
	result.merge(rightRail);

	if (hasCrossties) {
		float crosstieElevation = -CROSSTIE_HEIGHT / 2.f;
		float crosstiePos = TILE_LENGTH / 4.f;

		// Back crosstie
		Shape3D backCrosstie = BasicShape::cuboid(
			CROSSTIE_WIDTH,
			CROSSTIE_HEIGHT,
			CROSSTIE_DEPTH,
			CROSSTIE_COLOR
		);
		backCrosstie.applyTransform(
			transform3D::translate(glm::vec3(0.f, crosstieElevation, crosstiePos))
		);
		result.merge(backCrosstie);

		// Front crosstie
		Shape3D frontCrosstie = BasicShape::cuboid(
			CROSSTIE_WIDTH,
			CROSSTIE_HEIGHT,
			CROSSTIE_DEPTH,
			CROSSTIE_COLOR
		);
		frontCrosstie.applyTransform(
			transform3D::translate(glm::vec3(0.f, crosstieElevation, -crosstiePos))
		);
		result.merge(frontCrosstie);
	}

	return result;
}

Shape3D curvedSegment(bool hasCrosstie, unsigned curveEdgeCount)
{
	Shape3D result;

	float R = TILE_LENGTH / 2.f;
	float railPos = TILE_LENGTH / 4.f;
	glm::vec3 circlesCenter(-R, 0.f, R);

	float angleRange = FULL_CIRCLE / 4.f;
	float angleStep = angleRange / curveEdgeCount;

	for (unsigned i = 0; i < curveEdgeCount; ++i) {
		float currentAngle = (i + 0.5f) * angleStep;
		float outerRadius = R + railPos;
		float innerRadius = R - railPos;

		// Outer Rail
		Shape3D outerSegment = BasicShape::cuboid(RAIL_WIDTH, RAIL_HEIGHT,
			outerRadius * angleStep, RAIL_COLOR);
		glm::mat4 outerTransform = 
			transform3D::translate(circlesCenter) * 
			transform3D::rotate(0.f, currentAngle, 0.f) * 
			transform3D::translate(outerRadius, 0.f, 0.f);

		outerSegment.applyTransform(outerTransform);
		result.merge(outerSegment);

		// Inner Rail
		Shape3D innerSegment = BasicShape::cuboid(RAIL_WIDTH, RAIL_HEIGHT,
			innerRadius * angleStep, RAIL_COLOR);
		glm::mat4 innerTransform = 
			transform3D::translate(circlesCenter) * 
			transform3D::rotate(0.f, currentAngle, 0.f) * 
			transform3D::translate(innerRadius, 0.f, 0.f);

		innerSegment.applyTransform(innerTransform);
		result.merge(innerSegment);
	}

	// Diagonal Crosstie
	if (hasCrosstie) {
		float elevation = -CROSSTIE_HEIGHT / 2.f;
		Shape3D crosstie = BasicShape::cuboid(
			CROSSTIE_WIDTH,
			CROSSTIE_HEIGHT,
			CROSSTIE_DEPTH,
			CROSSTIE_COLOR
		);

		glm::mat4 crosstieTransform =
			transform3D::translate(circlesCenter.x, elevation, circlesCenter.z) *
			transform3D::rotate(0.f, HALF_TURN_ANGLE, 0.f) *
			transform3D::translate(R, 0.f, 0.f);

		crosstie.applyTransform(crosstieTransform);
		result.merge(crosstie);
	}

	return result;
}

Shape3D ThreeWaySegment()
{
	Shape3D result;

	Shape3D straight = straightSegment(true);
	result.merge(straight);

	Shape3D curve = curvedSegment(false);
	result.merge(curve);

	curve.applyTransform(
		transform3D::rotate(0.f, -TURN_ANGLE, 0.f)
	);
	result.merge(curve);

	return result;
}

Shape3D FourWaySegment()
{
	Shape3D result;

	glm::mat4 rotation = transform3D::rotate(0.f, -TURN_ANGLE, 0.f);

	Shape3D straight = straightSegment(false);
	result.merge(straight);

	straight.applyTransform(rotation);
	result.merge(straight);

	Shape3D curve = curvedSegment(false);
	result.merge(curve);

	for (int i = 0; i < 3; i++) {
		curve.applyTransform(rotation);
		result.merge(curve);
	}

	return result;
}

Shape3D BridgeSegment()
{
	Shape3D result;
	float railPos = TILE_LENGTH / 4.f;

	// Rails
	Shape3D rail = BasicShape::cuboid(
		RAIL_WIDTH, 
		RAIL_HEIGHT, 
		TILE_LENGTH, 
		BRIDGE_COLOR
	);

	Shape3D leftRail = rail;
	leftRail.applyTransform(transform3D::translate(-railPos, 0.f, 0.f));
	result.merge(leftRail);

	Shape3D rightRail = rail;
	rightRail.applyTransform(transform3D::translate(railPos, 0.f, 0.f));
	result.merge(rightRail);

	// Beams setup
	float h = 3.f * TILE_LENGTH / 4.f; // Tower height
	float d = TILE_LENGTH / 2.f; // Horizontal distance to edge
	float beamLen = std::sqrt(h * h + d * d);
	float angle = std::atan2(h, d);

	// Front Beam
	Shape3D front = BasicShape::cuboid(BRIDGE_BEAM_WIDTH, BRIDGE_BEAM_HEIGHT,
		beamLen, BRIDGE_COLOR);
	front.applyTransform(transform3D::rotate(angle, 0.f, 0.f));
	front.applyTransform(transform3D::translate(0.f, h / 2.f, d / 2.f));

	// Back Beam
	Shape3D back = BasicShape::cuboid(BRIDGE_BEAM_WIDTH, BRIDGE_BEAM_HEIGHT,
		beamLen, BRIDGE_COLOR);
	back.applyTransform(transform3D::rotate(-angle, 0.f, 0.f));
	back.applyTransform(transform3D::translate(0.f, h / 2.f, -d / 2.f));

	Shape3D sideBeam;
	sideBeam.merge(front);
	sideBeam.merge(back);

	// Position side beams relative to rails
	float sideOffset = railPos + RAIL_WIDTH;

	Shape3D leftSide = sideBeam;
	leftSide.applyTransform(transform3D::translate(-sideOffset, 0.f, 0.f));
	result.merge(leftSide);

	Shape3D rightSide = sideBeam;
	rightSide.applyTransform(transform3D::translate(sideOffset, 0.f, 0.f));
	result.merge(rightSide);

	return result;
}

Shape3D MountainSegment()
{
	Shape3D result;
	float stepPos = TILE_LENGTH / 4.f;

	float stepDepth = TILE_LENGTH / (2.f * MOUNTAIN_STEPS_COUNT);

	Shape3D step = BasicShape::cuboid(
		MOUNTAIN_STEPS_WIDTH,
		MOUNTAIN_STEPS_HEIGHT,
		stepDepth,
		MOUNTAIN_STEPS_COLOR
	);

	for (size_t i = 0; i < MOUNTAIN_STEPS_COUNT; i++) {
		float zPos = TILE_LENGTH / 2.f - 2.f * i * stepDepth;

		Shape3D currentLeftStep = step;
		currentLeftStep.applyTransform(
			transform3D::translate(-stepPos, 0.f, zPos)
		);
		result.merge(currentLeftStep);

		Shape3D currentRightStep = step;
		currentRightStep.applyTransform(
			transform3D::translate(stepPos, 0.f, zPos)
		);
		result.merge(currentRightStep);
	}

	return result;
}

Shape3D getCorrespondingGrassRail(RailOrientation orientation)
{
	Shape3D result;

	glm::mat4 clockwise_rotation = transform3D::rotate(0.f, -TURN_ANGLE, 0.f);
	glm::mat4 counter_clockwise_rotation = transform3D::rotate(0.f, TURN_ANGLE, 0.f);
	glm::mat4 half_turn_rotation = transform3D::rotate(0.f, DOUBLE_TURN_ANGLE, 0.f);

	switch (orientation) {
		// No rail
		case RailOrientation::NONE:
			break;

		// Straight segments
		case RAIL_NORTH_SOUTH:
			result = straightSegment(true);
			break;

		case RAIL_EAST_WEST:
			result = straightSegment(true);
			result.applyTransform(clockwise_rotation);
			break;

		// Curved segments
		case RAIL_NORTH_EAST:
			result = curvedSegment(true);
			result.applyTransform(half_turn_rotation);
			
			break;

		case RAIL_NORTH_WEST:
			result = curvedSegment(true);
			result.applyTransform(clockwise_rotation);
			break;

		case RAIL_SOUTH_EAST:
			result = curvedSegment(true);
			result.applyTransform(counter_clockwise_rotation);
			break;

		case RAIL_SOUTH_WEST:
			result = curvedSegment(true);
			break;

		// Three-way segments
		case RAIL_T_NORTH_SOUTH_EAST:
			result = ThreeWaySegment();
			result.applyTransform(half_turn_rotation);
			break;

		case RAIL_T_NORTH_SOUTH_WEST:
			result = ThreeWaySegment();
			break;

		case RAIL_T_EAST_WEST_NORTH:
			result = ThreeWaySegment();
			result.applyTransform(clockwise_rotation);
			break;

		case RAIL_T_EAST_WEST_SOUTH:
			result = ThreeWaySegment();
			result.applyTransform(counter_clockwise_rotation);
			break;

		// Four-way intersection
		case RAIL_INTERSECTION:
			result = FourWaySegment();
			break;

		default:
			throw std::invalid_argument("Unsupported grass rail orientation");
	}

	return result;
}

Shape3D getCorrespondingWaterRail(RailOrientation orientation)
{
	Shape3D result;

	glm::mat4 clockwise_rotation = transform3D::rotate(0.f, -TURN_ANGLE, 0.f);

	switch (orientation) {
		// No rail
		case RailOrientation::NONE:
			break;

		case RAIL_NORTH_SOUTH:
			result = BridgeSegment();
			break;

		case RAIL_EAST_WEST:
			result = BridgeSegment();
			result.applyTransform(clockwise_rotation);
			break;

		default:
			throw std::invalid_argument("Unsupported water rail orientation");
	}

	return result;
}

Shape3D getCorrespondingMountainRail(RailOrientation orientation)
{
	Shape3D result;

	glm::mat4 clockwise_rotation = transform3D::rotate(0.f, -TURN_ANGLE, 0.f);

	switch (orientation) {
		// No rail
		case RailOrientation::NONE:
			break;

		case RAIL_NORTH_SOUTH:
			result = MountainSegment();
			break;

		case RAIL_EAST_WEST:
			result = MountainSegment();
			result.applyTransform(clockwise_rotation);
			break;

		default:
			throw std::invalid_argument("Unsupported mountain rail orientation");
	}

	return result;
}

Shape3D getCorrespondingRail(RailOrientation orientation, TileType type)
{
	switch (type) {
		case TileType::GRASS:
			return getCorrespondingGrassRail(orientation);

		case TileType::WATER:
			return getCorrespondingWaterRail(orientation);

		case TileType::MOUNTAIN:
			return getCorrespondingMountainRail(orientation);

		default:
			throw std::invalid_argument("Unknown tile type for rail");
	}
}
