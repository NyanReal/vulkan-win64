#pragma once
#include "camera.h"
#include "mesh.h"
#include "vulkan_context.h"
#include <glm/glm.hpp>
#include <string>
#include <vector>


struct UniformBufferObject {
  glm::mat4 model;
  glm::mat4 view;
  glm::mat4 proj;
  glm::vec3 lightDir;
  float _pad0;
  glm::vec3 viewPos;
  float _pad1;
};

class Renderer {
public:
  void init(VulkanContext &context);
  void cleanup();
  void recreate();

  bool beginFrame(uint32_t &imageIndex);
  void endFrame(uint32_t imageIndex);
  void drawMesh(const Mesh &mesh, const Camera &camera,
                const glm::mat4 &modelMatrix);

  VkCommandBuffer getCurrentCommandBuffer() const {
    return m_commandBuffers[m_currentFrame];
  }

  static const int MAX_FRAMES_IN_FLIGHT = 2;

private:
  void createGraphicsPipeline();
  void createDescriptorSetLayout();
  void createUniformBuffers();
  void createDescriptorSets();
  void createCommandBuffers();
  void createSyncObjects();

  VkShaderModule createShaderModule(const std::vector<char> &code);
  std::vector<char> readFile(const std::string &filename);
  void updateUniformBuffer(const Camera &camera, const glm::mat4 &modelMatrix);

  VulkanContext *m_context = nullptr;

  VkPipelineLayout m_pipelineLayout = VK_NULL_HANDLE;
  VkPipeline m_graphicsPipeline = VK_NULL_HANDLE;
  VkDescriptorSetLayout m_descriptorSetLayout = VK_NULL_HANDLE;

  std::vector<VkBuffer> m_uniformBuffers;
  std::vector<VkDeviceMemory> m_uniformBuffersMemory;
  std::vector<void *> m_uniformBuffersMapped;
  std::vector<VkDescriptorSet> m_descriptorSets;

  std::vector<VkCommandBuffer> m_commandBuffers;
  std::vector<VkSemaphore> m_imageAvailableSemaphores;
  std::vector<VkSemaphore> m_renderFinishedSemaphores;
  std::vector<VkFence> m_inFlightFences;

  uint32_t m_currentFrame = 0;
  bool m_framebufferResized = false;
};
