#pragma once

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

constexpr float DEFAULT_Z_NEAR = 0.01f;
constexpr float DEFAULT_Z_FAR = 200.f;

class Camera
{
public:
	Camera();

	const glm::vec3& getPosition() const;
	const glm::mat4& getViewMatrix() const;
	const glm::mat4& getProjectionMatrix() const;

	void setPerspectiveProjection(
		float fov, 
		float aspectRatio,
		float zNear = DEFAULT_Z_NEAR,
		float zFar = DEFAULT_Z_FAR
	);

	void setOrthographicProjection(
		float left, 
		float right, 
		float bottom, 
		float top, 
		float zNear = DEFAULT_Z_NEAR, 
		float zFar = DEFAULT_Z_FAR
	);

	void setFirstPerson();
	void setThirdPerson();

	void setFirstPersonPosition(const glm::vec3& position);
	void setThirdPersonTarget(const glm::vec3& targetPos);
	void setDistanceFromTarget(float distance);

	void setWorldUp(const glm::vec3& worldUp);

	void moveForward(float distance);
	void translateForward(float distance);
	void translateUpward(float distance);
	void translateRight(float distance);

	void rotatePitch(float angle);
	void rotateYaw(float angle);
private:
	bool thirdPerson;
	glm::vec3 position;
	glm::vec3 targetPos;
	glm::vec3 worldUp;
	float pitch;
	float yaw;
	float distanceFromTarget;

	glm::mat4 viewMatrix;
	glm::mat4 projectionMatrix;
	void updateView();
	void updateViewMatrix();

	glm::vec3 forward;
	glm::vec3 right;
	glm::vec3 up;
};
