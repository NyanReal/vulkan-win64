#include "camera.h"
#include <algorithm>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>


void Camera::init(float fovDegrees, float aspectRatio, float nearPlane,
                  float farPlane) {
  m_fov = fovDegrees;
  m_aspectRatio = aspectRatio;
  m_nearPlane = nearPlane;
  m_farPlane = farPlane;
  updatePosition();
}

void Camera::rotate(float deltaX, float deltaY) {
  m_yaw += deltaX * m_rotateSpeed;
  m_pitch += deltaY * m_rotateSpeed;
  m_pitch = std::clamp(m_pitch, -89.0f, 89.0f);
  updatePosition();
}

void Camera::zoom(float delta) {
  m_distance -= delta * m_zoomSpeed;
  m_distance = std::clamp(m_distance, m_minDistance, m_maxDistance);
  updatePosition();
}

void Camera::pan(float deltaX, float deltaY) {
  glm::vec3 forward = glm::normalize(m_target - m_position);
  glm::vec3 right = glm::normalize(glm::cross(forward, m_up));
  glm::vec3 up = glm::normalize(glm::cross(right, forward));

  m_target += (-right * deltaX + up * deltaY) * m_panSpeed * m_distance;
  updatePosition();
}

void Camera::setAspectRatio(float aspect) { m_aspectRatio = aspect; }

void Camera::fitToModel(const glm::vec3 &center, float radius) {
  m_target = center;
  m_distance = radius * 2.5f;
  m_yaw = 30.0f;
  m_pitch = 20.0f;
  updatePosition();
}

glm::mat4 Camera::getViewMatrix() const {
  return glm::lookAt(m_position, m_target, m_up);
}

glm::mat4 Camera::getProjectionMatrix() const {
  auto proj = glm::perspective(glm::radians(m_fov), m_aspectRatio, m_nearPlane,
                               m_farPlane);
  proj[1][1] *= -1; // Vulkan Y-axis flip
  return proj;
}

glm::vec3 Camera::getPosition() const { return m_position; }

void Camera::updatePosition() {
  float yawRad = glm::radians(m_yaw);
  float pitchRad = glm::radians(m_pitch);

  m_position.x = m_target.x + m_distance * cos(pitchRad) * sin(yawRad);
  m_position.y = m_target.y + m_distance * sin(pitchRad);
  m_position.z = m_target.z + m_distance * cos(pitchRad) * cos(yawRad);
}
