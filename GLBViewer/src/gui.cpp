#include "gui.h"
#include <cstring>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_vulkan.h>


void Gui::init(VulkanContext &context, GLFWwindow *window) {
  m_context = &context;

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

  // Dark theme with custom colors
  ImGui::StyleColorsDark();
  ImGuiStyle &style = ImGui::GetStyle();
  style.WindowRounding = 8.0f;
  style.FrameRounding = 4.0f;
  style.GrabRounding = 4.0f;
  style.WindowBorderSize = 0.0f;
  style.FrameBorderSize = 0.0f;
  style.WindowPadding = ImVec2(12, 12);

  auto &colors = style.Colors;
  colors[ImGuiCol_WindowBg] = ImVec4(0.10f, 0.10f, 0.12f, 0.90f);
  colors[ImGuiCol_Header] = ImVec4(0.20f, 0.22f, 0.27f, 1.00f);
  colors[ImGuiCol_HeaderHovered] = ImVec4(0.26f, 0.29f, 0.34f, 1.00f);
  colors[ImGuiCol_Button] = ImVec4(0.24f, 0.40f, 0.95f, 1.00f);
  colors[ImGuiCol_ButtonHovered] = ImVec4(0.34f, 0.50f, 1.00f, 1.00f);
  colors[ImGuiCol_ButtonActive] = ImVec4(0.15f, 0.30f, 0.85f, 1.00f);
  colors[ImGuiCol_FrameBg] = ImVec4(0.15f, 0.15f, 0.18f, 1.00f);
  colors[ImGuiCol_TitleBg] = ImVec4(0.10f, 0.10f, 0.12f, 1.00f);
  colors[ImGuiCol_TitleBgActive] = ImVec4(0.14f, 0.14f, 0.17f, 1.00f);

  ImGui_ImplGlfw_InitForVulkan(window, true);

  ImGui_ImplVulkan_InitInfo initInfo{};
  initInfo.Instance = context.getInstance();
  initInfo.PhysicalDevice = context.getPhysicalDevice();
  initInfo.Device = context.getDevice();
  initInfo.QueueFamily = context.getGraphicsQueueFamily();
  initInfo.Queue = context.getGraphicsQueue();
  initInfo.DescriptorPool = context.getDescriptorPool();
  initInfo.MinImageCount = 2;
  initInfo.ImageCount = context.getImageCount();
  initInfo.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
  initInfo.RenderPass = context.getRenderPass();
  initInfo.Subpass = 0;

  ImGui_ImplVulkan_Init(&initInfo);

  // Upload fonts
  auto cmd = context.beginSingleTimeCommands();
  ImGui_ImplVulkan_CreateFontsTexture();
  context.endSingleTimeCommands(cmd);
}

void Gui::cleanup() {
  ImGui_ImplVulkan_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
}

void Gui::newFrame() {
  ImGui_ImplVulkan_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();

  // Main panel
  ImGui::SetNextWindowPos(ImVec2(16, 16), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowSize(ImVec2(280, 0), ImGuiCond_FirstUseEver);

  ImGui::Begin("GLB Viewer", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

  if (ImGui::Button("Open GLB File...", ImVec2(-1, 36))) {
    m_openFileRequested = true;
  }

  ImGui::Separator();
  ImGui::TextWrapped("%s", m_modelInfo);

  ImGui::Separator();
  ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "Controls:");
  ImGui::BulletText("LMB drag: Rotate");
  ImGui::BulletText("RMB drag: Pan");
  ImGui::BulletText("Scroll: Zoom");

  ImGui::End();
}

void Gui::render(VkCommandBuffer commandBuffer) {
  ImGui::Render();
  ImGui_ImplVulkan_RenderDrawData(ImGui::GetDrawData(), commandBuffer);
}

void Gui::setModelInfo(const char *info) {
  strncpy(m_modelInfo, info, sizeof(m_modelInfo) - 1);
  m_modelInfo[sizeof(m_modelInfo) - 1] = '\0';
}
