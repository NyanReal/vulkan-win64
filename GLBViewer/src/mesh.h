#pragma once
#include "vulkan_context.h"
#include <glm/glm.hpp>
#include <string>
#include <vector>


struct Vertex {
  glm::vec3 position;
  glm::vec3 normal;
  glm::vec2 texCoord;

  static VkVertexInputBindingDescription getBindingDescription();
  static std::vector<VkVertexInputAttributeDescription>
  getAttributeDescriptions();
};

struct MeshPrimitive {
  uint32_t indexCount = 0;
  uint32_t indexOffset = 0;
  int32_t vertexOffset = 0;
};

class Mesh {
public:
  bool loadFromGLB(const std::string &filepath, VulkanContext &context);
  void cleanup(VkDevice device);

  VkBuffer getVertexBuffer() const { return m_vertexBuffer; }
  VkBuffer getIndexBuffer() const { return m_indexBuffer; }
  const std::vector<MeshPrimitive> &getPrimitives() const {
    return m_primitives;
  }
  uint32_t getTotalIndexCount() const { return m_totalIndexCount; }

  glm::vec3 getCenter() const { return m_center; }
  float getRadius() const { return m_radius; }

private:
  VkBuffer m_vertexBuffer = VK_NULL_HANDLE;
  VkDeviceMemory m_vertexBufferMemory = VK_NULL_HANDLE;
  VkBuffer m_indexBuffer = VK_NULL_HANDLE;
  VkDeviceMemory m_indexBufferMemory = VK_NULL_HANDLE;

  std::vector<MeshPrimitive> m_primitives;
  uint32_t m_totalIndexCount = 0;

  glm::vec3 m_center = glm::vec3(0.0f);
  float m_radius = 1.0f;
};
