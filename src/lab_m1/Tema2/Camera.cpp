#include "Camera.h"

#include <glm/geometric.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/ext/matrix_clip_space.hpp>
#include <numbers>

constexpr float PITCH_LIMIT_TOLERANCE = 0.01f;
constexpr float MIN_PITCH = -std::numbers::pi / 2.f + PITCH_LIMIT_TOLERANCE;
constexpr float MAX_PITCH = PITCH_LIMIT_TOLERANCE;

Camera::Camera()
{
	pitch = -std::numbers::pi / 6.f;
	yaw = std::numbers::pi;
	distanceFromTarget = 0.f;
	thirdPerson = false;
	position = glm::vec3(0.f, 0.f, 0.f);
	worldUp = glm::vec3(0.f, 1.f, 0.f);
	updateView();
}

const glm::vec3& Camera::getPosition() const
{
	return position;
}

const glm::mat4& Camera::getViewMatrix() const
{
	return viewMatrix;
}

const glm::mat4& Camera::getProjectionMatrix() const
{
	return projectionMatrix;
}

void Camera::setPerspectiveProjection(
	float fov, 
	float aspectRatio, 
	float zNear, 
	float zFar)
{
	projectionMatrix = glm::perspective(fov, aspectRatio, zNear, zFar);
}

void Camera::setOrthographicProjection(
	float left, 
	float right,
	float bottom, 
	float top,
	float zNear,
	float zFar)
{
	projectionMatrix = glm::ortho(left, right, bottom, top, zNear, zFar);
}

void Camera::updateViewMatrix()
{
	viewMatrix = glm::lookAt(position, position + forward, up);
}

void Camera::updateView()
{
	forward.x = std::cos(yaw) * std::cos(pitch);
	forward.y = std::sin(pitch);
	forward.z = std::sin(yaw) * std::cos(pitch);
	forward = glm::normalize(forward);

	if (thirdPerson) {
		position = targetPos - forward * distanceFromTarget;
	}

	right = glm::normalize(glm::cross(forward, worldUp));
	up = glm::cross(right, forward);

	updateViewMatrix();
}

void Camera::setFirstPerson()
{
	thirdPerson = false;
}

void Camera::setThirdPerson()
{
	thirdPerson = true;
}

void Camera::setFirstPersonPosition(const glm::vec3& position)
{
	this->position = position;
	updateView();
}

void Camera::setThirdPersonTarget(const glm::vec3& targetPos)
{
	this->targetPos = targetPos;
	updateView();
}

void Camera::setWorldUp(const glm::vec3& worldUp)
{
	this->worldUp = worldUp;
	updateView();
}

void Camera::setDistanceFromTarget(float distance)
{
	distanceFromTarget = distance;
	updateView();
}

// Keeps the same height, regardless where the camera is looking
void Camera::moveForward(float distance)
{
	glm::vec3 direction = glm::vec3(forward.x, 0.f, forward.z);
	position += glm::normalize(direction) * distance;

	updateViewMatrix();
}

// May vary height
void Camera::translateForward(float distance)
{
	position += forward * distance;

	updateViewMatrix();
}

void Camera::translateUpward(float distance)
{
	position += up * distance;

	updateViewMatrix();
}

void Camera::translateRight(float distance)
{
	glm::vec3 direction = glm::cross(forward, up);
	position += glm::normalize(direction) * distance;

	updateViewMatrix();
}

void Camera::rotatePitch(float angle)
{
	pitch -= angle;
	if (pitch < MIN_PITCH) {
		pitch = MIN_PITCH;
	}
	else if (pitch > MAX_PITCH) {
		pitch = MAX_PITCH;
	}

	updateView();
}

void Camera::rotateYaw(float angle)
{
	yaw += angle;

	updateView();
}
