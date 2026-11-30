#include "Level.h"
#include <fstream>
#include <sstream>
#include "../shapes/BasicShape.h"
#include "../shapes/Rails.h"
#include <numbers>

static bool getNextLine(std::ifstream& fin, std::string& line)
{
	// Stop at the first non-empty or non-comment line
	while (std::getline(fin, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		if (!line.empty() && line[0] != '#') {
			return true;
		}
	}

	// Return false if we reached the end of file
	return false;
}

Level::Level()
{
	rows = 0;
	columns = 0;

	tiles = nullptr;
	elevations = nullptr;

	locomotiveRow = 0;
	locomotiveCol = 0;

	currentDirection = TrainDirection::EAST;
	interpolationProgress = 0.f;
	desiredTurn = TrainTurn::STRAIGHT;

	mainStation = {};
	woodStation = {};
	goldStation = {};
	rubyStation = {};
}

Level::~Level()
{
	delete tiles;
	delete elevations;
}

bool Level::load(const std::string& filename)
{
	// Open the file
	std::ifstream fin(filename, std::ios::in);
	if (!fin.is_open()) {
		return false;
	}

	std::string line;

	// Check header
	if (!getNextLine(fin, line) || line != "RAIL_DASH_FREIGHT_FRENZY_LEVEL") {
		return false;
	}

	// Read rows and columns
	if (!getNextLine(fin, line)) {
		return false;
	}
	
	std::stringstream ssDimensions(line);
	if (!(ssDimensions >> rows >> columns)) {
		return false;
	}

	tiles = new Array2D<Tile>(rows, columns);

	// Read tile types
	for (size_t row = 0; row < rows; row++) {
		if (!getNextLine(fin, line)) {
			return false;
		}
		std::stringstream ssTile(line);
		for (size_t col = 0; col < columns; col++) {
			int tileValue;
			if (ssTile >> tileValue) {
				tiles->at(row, col).type = static_cast<TileType>(tileValue);
			}
		}
	}

	// Elevation grid is one size larger in both dimensions
	elevations = new Array2D<float>(rows + 1, columns + 1);

	// Read elevations (rows + 1 and columns + 1)
	for (size_t row = 0; row <= rows; row++) {
		if (!getNextLine(fin, line)) {
			return false;
		}
		std::stringstream ssElevation(line);
		for (size_t col = 0; col <= columns; col++) {
			float elevation;
			if (ssElevation >> elevation) {
				elevations->at(row, col) = elevation;
			}
		}
	}

	// Read rail orientations
	for (size_t row = 0; row < rows; row++) {
		if (!getNextLine(fin, line)) {
			return false;
		}
		std::stringstream ssRail(line);
		for (size_t col = 0; col < columns; col++) {
			int railValue;
			if (ssRail >> railValue) {
				tiles->at(row, col).rail = static_cast<RailOrientation>(railValue);
			}
		}
	}
	// Read locomotive position and direction
	if (!getNextLine(fin, line)) {
		return false;
	}
	std::stringstream ssLocomotive(line);
	int directionValue;
	if (!(ssLocomotive >> locomotiveRow >> locomotiveCol >> directionValue)) {
		return false;
	}
	currentDirection = static_cast<TrainDirection>(directionValue);

	// Prepare the locomotive to be displayed
	currentState = getInterpolationKeyframe(locomotiveRow, locomotiveCol, currentDirection);
	currentState.direction = currentDirection;
	previousState = currentState;
	computeNextInterpolationState();

	// Read main station position
	if (!getNextLine(fin, line)) {
		return false;
	}
	std::stringstream ssMainStation(line);
	if (!(ssMainStation >> mainStation.row >> mainStation.col)) {
		return false;
	}

	// Read wood station position
	if (!getNextLine(fin, line)) {
		return false;
	}
	std::stringstream ssWoodStation(line);
	if (!(ssWoodStation >> woodStation.row >> woodStation.col)) {
		return false;
	}

	// Read gold station postion
	if (!getNextLine(fin, line)) {
		return false;
	}
	std::stringstream ssGoldStation(line);
	if (!(ssGoldStation >> goldStation.row >> goldStation.col)) {
		return false;
	}

	// Read ruby station position
	if (!getNextLine(fin, line)) {
		return false;
	}
	std::stringstream ssRubyStation(line);
	if (!(ssRubyStation >> rubyStation.row >> rubyStation.col)) {
		return false;
	}

	// Initialize vectors
	computeTilesVectors();

	return true;
}

size_t Level::getRows()
{
	return rows;
}

size_t Level::getColumns()
{
	return columns;
}

void Level::update(float deltaTime, float speed)
{
	// Update interpolation progress
	interpolationProgress += speed * deltaTime;
	if (interpolationProgress > 1.f) {
		interpolationProgress -= 1.f;

		previousState = currentState;
		currentState = nextState;
		currentDirection = nextState.direction;

		switch (currentDirection) {
			case TrainDirection::NORTH:
				locomotiveRow--;
				break;
			case TrainDirection::SOUTH:
				locomotiveRow++;
				break;
			case TrainDirection::EAST:
				locomotiveCol++;
				break;
			case TrainDirection::WEST:
				locomotiveCol--;
				break;
			default:
				break;
		}

		computeNextInterpolationState();
	}
}

void Level::setDesiredTurn(TrainTurn turn)
{
	desiredTurn = turn;
}

InterpolationState Level::getLocomotiveInterpolationState() const
{
	return getIntermediateState(currentState, nextState, 0.f);
}

InterpolationState Level::getWagonInterpolationState() const
{
	return getIntermediateState(previousState, currentState, -0.15f);
}

InterpolationState Level::getMainStationInterpolationState() const
{
	return getInterpolationKeyframe(
		mainStation.row, 
		mainStation.col, 
		TrainDirection::NORTH
	);
}

InterpolationState Level::getResourceStationInterpolationState(Resource resource) const
{
	switch (resource) {
		case Resource::WOOD:
			return getInterpolationKeyframe(
				woodStation.row,
				woodStation.col,
				TrainDirection::NORTH
			);
		case Resource::GOLD:
			return getInterpolationKeyframe(
				goldStation.row,
				goldStation.col,
				TrainDirection::NORTH
			);
		case Resource::RUBY:
			return getInterpolationKeyframe(
				rubyStation.row,
				rubyStation.col,
				TrainDirection::NORTH
			);
		default:
			throw std::invalid_argument("Invalid resource type");
	}
}


InterpolationState Level::getInterpolationKeyframe(size_t row, size_t col, TrainDirection direction) const
{
	InterpolationState result;

	result.position = getKeyframePosition(row, col);
	result.rotation = getKeyframeRotation(row, col, direction);

	return result;
}

InterpolationState Level::getIntermediateState(
	InterpolationState current, 
	InterpolationState next, 
	float offset
) const
{
	InterpolationState result;
	result.position = glm::mix(
		current.position, 
		next.position, 
		interpolationProgress + offset
	);

	result.rotation = Rotation::mix(
		current.rotation, 
		next.rotation, 
		interpolationProgress + offset
	);
	return result;
}

void Level::computeNextInterpolationState()
{
	Tile& currentTile = tiles->at(locomotiveRow, locomotiveCol);
	RailOrientation rails = currentTile.rail;

	RailOrientation fromSide;
	switch (currentDirection) {
		case TrainDirection::NORTH: 
			fromSide = RailOrientation::SOUTH;
			break;
		case TrainDirection::SOUTH: 
			fromSide = RailOrientation::NORTH;
			break;
		case TrainDirection::EAST:  
			fromSide = RailOrientation::WEST; 
			break;
		case TrainDirection::WEST:  
			fromSide = RailOrientation::EAST; 
			break;
		default:
			fromSide = RailOrientation::NONE;
			break;
	}

	std::vector<TrainDirection> possibleNextDir;
	if ((rails & RailOrientation::NORTH) != RailOrientation::NONE 
		&& fromSide != RailOrientation::NORTH) 
	{
		possibleNextDir.push_back(TrainDirection::NORTH);
	}
		
	if ((rails & RailOrientation::SOUTH) != RailOrientation::NONE
		&& fromSide != RailOrientation::SOUTH) 
	{
		possibleNextDir.push_back(TrainDirection::SOUTH);
	}
		
	if ((rails & RailOrientation::EAST) != RailOrientation::NONE 
		&& fromSide != RailOrientation::EAST) 
	{
		possibleNextDir.push_back(TrainDirection::EAST);
	}
		
	if ((rails & RailOrientation::WEST) != RailOrientation::NONE 
		&& fromSide != RailOrientation::WEST) 
	{
		possibleNextDir.push_back(TrainDirection::WEST);
	}	

	TrainDirection nextDir = currentDirection; // Default to forward

	if (!possibleNextDir.empty()) {
		// Find the direction matching user input
		bool foundDesired = false;
		for (TrainDirection dir : possibleNextDir) {
			if (dir == getDirectionForTurn(currentDirection, desiredTurn)) {
				nextDir = dir;
				foundDesired = true;
				break;
			}
		}

		// Default to the first available if the desired one is impossible
		if (!foundDesired) {
			nextDir = possibleNextDir[0];
		}
	}

	// Set the target state for the next tile center
	nextState = getInterpolationKeyframe(locomotiveRow, locomotiveCol, nextDir);
	nextState.direction = nextDir;
}

TrainDirection Level::getDirectionForTurn(TrainDirection current, TrainTurn turn)
{
	if (turn == TrainTurn::STRAIGHT) 
		return current;

	switch (current) {
		case TrainDirection::NORTH:
			return (turn == TrainTurn::LEFT) ? TrainDirection::WEST : TrainDirection::EAST;
		case TrainDirection::SOUTH:
			return (turn == TrainTurn::LEFT) ? TrainDirection::EAST : TrainDirection::WEST;
		case TrainDirection::EAST:
			return (turn == TrainTurn::LEFT) ? TrainDirection::NORTH : TrainDirection::SOUTH;
		case TrainDirection::WEST:
			return (turn == TrainTurn::LEFT) ? TrainDirection::SOUTH : TrainDirection::NORTH;
		default:
			return current;
	}
}

bool Level::isLocomotiveNextTo(size_t row, size_t col) const
{
	if (row + 1 == locomotiveRow && col == locomotiveCol) {
		return true;
	}
	if (row - 1 == locomotiveRow && col == locomotiveCol) {
		return true;
	}
	if (row == locomotiveRow && col + 1 == locomotiveCol) {
		return true;
	}
	if (row == locomotiveRow && col - 1 == locomotiveCol) {
		return true;
	}
	return false;
}

glm::vec3 Level::getKeyframePosition(size_t row, size_t col) const
{
	glm::vec3 tileCenter = tiles->at(row, col).center;
	float upOffset = RAIL_RISE_ABOVE_GROUND + RAIL_HEIGHT / 2.f 
		+ PLATFORM_HEIGHT / 2.f + 2.f * WHEEL_RADIUS;

	return tileCenter + upOffset * tiles->at(row, col).up;
}

Rotation Level::getKeyframeRotation(size_t row, size_t col, TrainDirection direction) const
{
	Rotation tileComponent = tiles->at(row, col).rotation;
	Rotation directionComponent;
	glm::vec3 upVector = tiles->at(row, col).up;

	switch (direction) {
		case TrainDirection::NORTH:
			directionComponent = Rotation(0.f, upVector);
			break;

		case TrainDirection::SOUTH:
			directionComponent = Rotation(std::numbers::pi, upVector);
			break;

		case TrainDirection::EAST:
			directionComponent = Rotation(-std::numbers::pi / 2.f, upVector);
			break;

		case TrainDirection::WEST:
			directionComponent = Rotation(std::numbers::pi / 2.f, upVector);
			break;
	}

	return tileComponent + directionComponent;
}

Shape3D Level::createGrassShape()
{
	return createShapeByType(TileType::GRASS, GRASS_COLOR);
}

Shape3D Level::createWaterShape()
{
	return createShapeByType(TileType::WATER, WATER_COLOR);
}

Shape3D Level::createMountainShape()
{
	return createShapeByType(TileType::MOUNTAIN, MOUNTAIN_COLOR);
}

Shape3D Level::createRailShape()
{
	Shape3D result;

	for (size_t row = 0; row < rows; row++) {
		for (size_t col = 0; col < columns; col++) {
			Tile& tile = tiles->at(row, col);
			RailOrientation orientation = tile.rail;

			// Skip tiles that don't have any rails
			if (orientation == RailOrientation::NONE) {
				continue;
			}

			Shape3D railSegement = getCorrespondingRail(orientation, tiles->at(row, col).type);

			glm::mat4 translationMatrix = transform3D::translate(
				tile.center + tile.up * RAIL_RISE_ABOVE_GROUND
			);

			// Create rotation matrix
			glm::mat4 rotationMatrix = transform3D::rotate(tile.rotation);

			// Apply transformations
			glm::mat4 transform = translationMatrix * rotationMatrix;
			railSegement.applyTransform(transform);

			result.merge(railSegement);
		}
	}

	return result;
}

bool Level::isNextToMainStation() const
{
	return isLocomotiveNextTo(mainStation.row, mainStation.col);
}

bool Level::isNextToResourceStation(Resource resource) const
{
	switch (resource) {
		case Resource::WOOD:
			return isLocomotiveNextTo(woodStation.row, woodStation.col);

		case Resource::GOLD:
			return isLocomotiveNextTo(goldStation.row, goldStation.col);

		case Resource::RUBY:
			return isLocomotiveNextTo(rubyStation.row, rubyStation.col);

		default:
			return false;
	}
}

void Level::computeTilesVectors()
{
	for (size_t row = 0; row < rows; row++) {
		for (size_t col = 0; col < columns; col++) {
			// Calculate the 4 corners of the tile in world space
			float x = col * TILE_LENGTH;
			float z = row * TILE_LENGTH;

			glm::vec3 bottomLeft = glm::vec3(
				x,
				elevations->at(row, col),
				z
			);
			glm::vec3 bottomRight = glm::vec3(
				x + TILE_LENGTH,
				elevations->at(row, col + 1),
				z
			);
			glm::vec3 topRight = glm::vec3(
				x + TILE_LENGTH,
				elevations->at(row + 1, col + 1),
				z + TILE_LENGTH
			);
			glm::vec3 topLeft = glm::vec3(
				x,
				elevations->at(row + 1, col),
				z + TILE_LENGTH
			);

			Tile& tile = tiles->at(row, col);

			// Compute the center of the tile
			tile.center = (bottomLeft + bottomRight + topRight + topLeft) / 4.f;

			// Compute the direction vectors
			tile.forward = glm::normalize(topLeft - bottomLeft);
			tile.right = glm::normalize(bottomRight - bottomLeft);
			tile.up = glm::normalize(glm::cross(tile.forward, tile.right));

			// Create rotation matrix
			glm::mat4 rotationMatrix(1.0f);
			rotationMatrix[0] = glm::vec4(tile.right, 0.f);
			rotationMatrix[1] = glm::vec4(tile.up, 0.f);
			rotationMatrix[2] = glm::vec4(tile.forward, 0.f);
			rotationMatrix[3] = glm::vec4(0.f, 0.f, 0.f, 1.f);

			// Save the rotation
			glm::quat quatRotation = glm::quat_cast(rotationMatrix);
			glm::vec3 eulerRot = glm::eulerAngles(quatRotation);

			tile.rotation.pitch = eulerRot.x;
			tile.rotation.yaw = eulerRot.y;
			tile.rotation.roll = eulerRot.z;
		}
	}
}

Shape3D Level::createShapeByType(TileType type, const glm::vec3& color) const
{
	Shape3D result;

	for (size_t row = 0; row < tiles->getRows(); row++) {
		for (size_t col = 0; col < tiles->getCols(); col++) {

			// Only process tiles that match the given type
			if (tiles->at(row, col).type != type) {
				continue;
			}

			float x = col * TILE_LENGTH;
			float z = row * TILE_LENGTH;

			glm::vec3 bottomLeft = glm::vec3(
				x,
				elevations->at(row, col),
				z
			);
			glm::vec3 bottomRight = glm::vec3(
				x + TILE_LENGTH,
				elevations->at(row, col + 1),
				z
			);
			glm::vec3 topRight = glm::vec3(
				x + TILE_LENGTH,
				elevations->at(row + 1, col + 1),
				z + TILE_LENGTH
			);
			glm::vec3 topLeft = glm::vec3(
				x,
				elevations->at(row + 1, col),
				z + TILE_LENGTH
			);

			Shape3D tileQuad = BasicShape::slantedRectangle(
				bottomLeft, bottomRight, topRight, topLeft, color
			);

			result.merge(tileQuad);
		}
	}

	return result;
}
