#pragma once

#include "Shape3D.h"
#include <glm/vec3.hpp>

constexpr float TRAIN_PART_LENGTH = 2.f;
constexpr float TRAIN_PART_WIDTH = 1.f;
constexpr float TRAIN_PART_HEIGHT = 1.5f;
constexpr glm::vec3 TRAIN_PART_COLOR = { 0.3f, 1.f, 0.7f };

constexpr float PLATFORM_LENGTH = TRAIN_PART_LENGTH;
constexpr float PLATFORM_WIDTH = TRAIN_PART_WIDTH;
constexpr float PLATFORM_HEIGHT_FRACTION = 0.1f;
constexpr float PLATFORM_HEIGHT = PLATFORM_HEIGHT_FRACTION * TRAIN_PART_HEIGHT;
constexpr glm::vec3 PLATFORM_COLOR = { 1.f, 1.f, 0.f };

constexpr float WAGON_LENGTH = TRAIN_PART_LENGTH;
constexpr float WAGON_WIDTH = TRAIN_PART_WIDTH;
constexpr float WAGON_HEIGHT_FRACTION = 0.8f;
constexpr float WAGON_HEIGHT = WAGON_HEIGHT_FRACTION * TRAIN_PART_HEIGHT;
constexpr glm::vec3 WAGON_COLOR = TRAIN_PART_COLOR;

constexpr float COCKPIT_LENGTH_FRACTION = 3.f / 8.f;
constexpr float COCKPIT_LENGTH = COCKPIT_LENGTH_FRACTION * TRAIN_PART_LENGTH;
constexpr float COCKPIT_WIDTH = TRAIN_PART_WIDTH;
constexpr float COCKPIT_HEIGHT_FRACTION = 0.8f;
constexpr float COCKPIT_HEIGHT = COCKPIT_HEIGHT_FRACTION * TRAIN_PART_HEIGHT;
constexpr glm::vec3 COCKPIT_COLOR = TRAIN_PART_COLOR;

constexpr float ENGINE_LENGTH_FRACTION = 4.5f / 8.f;
constexpr float ENGINE_LENGTH = ENGINE_LENGTH_FRACTION * TRAIN_PART_LENGTH;
constexpr float ENGINE_WIDTH_FRACTION = 0.5f;
constexpr float ENGINE_WIDTH = ENGINE_WIDTH_FRACTION * TRAIN_PART_HEIGHT;
constexpr glm::vec3 ENGINE_COLOR = { 0.f, 0.f, 1.f };

constexpr float TIP_LENGTH_FRACTION = 0.5f / 8.f;
constexpr float TIP_LENGTH = TIP_LENGTH_FRACTION * TRAIN_PART_LENGTH;
constexpr float TIP_WIDTH = ENGINE_WIDTH / 4.f;
constexpr glm::vec3 TIP_COLOR = { 1.f, 0.f, 1.f };

constexpr float WHEEL_HEIGHT_FRACTION = 0.125f;
constexpr float WHEEL_RADIUS = TRAIN_PART_LENGTH * WHEEL_HEIGHT_FRACTION / 2.f;
constexpr float WHEEL_THICKNESS = 0.25f * TRAIN_PART_WIDTH;
constexpr glm::vec3 WHEEL_COLOR = { 1.f, 0.f, 0.f };
constexpr glm::vec3 WHEEL_CAP_COLOR = { 0.2f, 0.0f, 0.0f };

Shape3D trainLocomotive();
Shape3D trainWagon();
Shape3D trainWheel();
