#pragma once
#include <glm/glm.hpp>

class Camera {
public:
  void init(float fovDegrees = 45.0f, float aspectRatio = 16.0f / 9.0f,
            float nearPlane = 0.1f, float farPlane = 100.0f);

  void rotate(float deltaX, float deltaY);
  void zoom(float delta);
  void pan(float deltaX, float deltaY);
  void setAspectRatio(float aspect);
  void fitToModel(const glm::vec3 &center, float radius);

  glm::mat4 getViewMatrix() const;
  glm::mat4 getProjectionMatrix() const;
  glm::vec3 getPosition() const;
  glm::vec3 getTarget() const { return m_target; }
  float getDistance() const { return m_distance; }

private:
  void updatePosition();

  glm::vec3 m_position = glm::vec3(0.0f, 0.0f, 3.0f);
  glm::vec3 m_target = glm::vec3(0.0f);
  glm::vec3 m_up = glm::vec3(0.0f, 1.0f, 0.0f);

  float m_yaw = 0.0f;
  float m_pitch = 0.0f;
  float m_distance = 3.0f;

  float m_fov;
  float m_aspectRatio;
  float m_nearPlane;
  float m_farPlane;

  float m_rotateSpeed = 0.3f;
  float m_zoomSpeed = 0.3f;
  float m_panSpeed = 0.005f;
  float m_minDistance = 0.1f;
  float m_maxDistance = 100.0f;
};
