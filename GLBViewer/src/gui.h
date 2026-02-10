#pragma once
#include "vulkan_context.h"

class Gui {
public:
  void init(VulkanContext &context, GLFWwindow *window);
  void cleanup();
  void newFrame();
  void render(VkCommandBuffer commandBuffer);

  // UI state
  bool wantsOpenFile() const { return m_openFileRequested; }
  void clearOpenFileRequest() { m_openFileRequested = false; }
  const char *getModelInfo() const { return m_modelInfo; }
  void setModelInfo(const char *info);

private:
  VulkanContext *m_context = nullptr;
  bool m_openFileRequested = false;
  char m_modelInfo[256] = "No model loaded";
};
