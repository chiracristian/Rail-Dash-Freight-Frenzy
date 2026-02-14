#pragma once

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <numbers>
constexpr float FULL_CIRCLE = 2.f * std::numbers::pi;

static float mixAngle(float a, float b, float t) {
	// Finds the shortest difference between two angles
	float diff = std::fmod(b - a + std::numbers::pi, FULL_CIRCLE) - std::numbers::pi;
	if (diff < -std::numbers::pi) diff += FULL_CIRCLE;
	return a + diff * t;
}

struct Rotation {
	float pitch;
	float yaw;
	float roll;

	Rotation()
	{
		pitch = 0.f;
		yaw = 0.f;
		roll = 0.f;
	}

	Rotation(float pitch, float yaw, float roll)
	{
		this->pitch = std::fmod(pitch, FULL_CIRCLE);
		this->yaw = std::fmod(yaw, FULL_CIRCLE);
		this->roll = std::fmod(roll, FULL_CIRCLE);
	}

	inline glm::quat toQuaternion() const
	{
		return glm::quat(glm::vec3(pitch, yaw, roll));
	}

	static Rotation fromQuaternion(const glm::quat& q)
	{
		glm::vec3 euler = glm::eulerAngles(q);
		return Rotation(euler.x, euler.y, euler.z);
	}

	Rotation(float angle, const glm::vec3& axis) {
		glm::quat q = glm::angleAxis(angle, glm::normalize(axis));
		glm::vec3 euler = glm::eulerAngles(q);
		pitch = euler.x;
		yaw = euler.y;
		roll = euler.z;
	}

	inline Rotation operator+(const Rotation& other) const {
		glm::quat q1 = this->toQuaternion();
		glm::quat q2 = other.toQuaternion();

		glm::quat combined = q2 * q1;

		return Rotation::fromQuaternion(combined);
	}

	static Rotation mix(Rotation first, Rotation second, float progress)
	{
		glm::quat q1 = first.toQuaternion();
		glm::quat q2 = second.toQuaternion();
		glm::quat interpolated = glm::slerp(q1, q2, progress);

		return Rotation::fromQuaternion(interpolated);
	}
};



namespace transform3D
{
	inline glm::mat4 translate(float x, float y, float z)
	{
		return glm::mat4(
			1.f, 0.f, 0.f, 0.f,
			0.f, 1.f, 0.f, 0.f,
			0.f, 0.f, 1.f, 0.f,
			  x,   y,   z, 1.f
		);
	}

	inline glm::mat4 translate(const glm::vec3& position)
	{
		return translate(position.x, position.y, position.z);
	}

	inline glm::mat4 scale(float x, float y, float z)
	{
		return glm::mat4(
			  x, 0.f, 0.f, 0.f,
			0.f,   y, 0.f, 0.f,
			0.f, 0.f,   z, 0.f,
			0.f, 0.f, 0.f, 1.f
		);
	}

	inline glm::mat4 rotate(float angle, const glm::vec3& axis)
	{
		return glm::rotate(glm::mat4(1.f), angle, axis);
	}

	inline glm::mat4 rotate(float pitchAngle, float yawAngle, float rollAngle)
	{
		return glm::mat4_cast(glm::quat(glm::vec3(pitchAngle, yawAngle, rollAngle)));
	}

	inline glm::mat4 rotate(const Rotation& rotation) {
		return rotate(rotation.pitch, rotation.yaw, rotation.roll);
	}
}
