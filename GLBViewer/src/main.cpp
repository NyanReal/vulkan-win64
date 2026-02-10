#ifdef _WIN32
#include <commdlg.h>
#include <shobjidl.h>
#include <windows.h>

#endif

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include "camera.h"
#include "gui.h"
#include "mesh.h"
#include "renderer.h"
#include "vulkan_context.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

// ── Globals for input handling ─────────────────────────────
static Camera g_camera;
static bool g_mouseLeftDown = false;
static bool g_mouseRightDown = false;
static double g_lastMouseX = 0, g_lastMouseY = 0;
static bool g_framebufferResized = false;

static void framebufferResizeCallback(GLFWwindow *window, int width,
                                      int height) {
  g_framebufferResized = true;
}

static void scrollCallback(GLFWwindow *window, double xOffset, double yOffset) {
  // Don't move camera when ImGui wants input
  if (ImGui::GetIO().WantCaptureMouse)
    return;
  g_camera.zoom(static_cast<float>(yOffset));
}

static void mouseButtonCallback(GLFWwindow *window, int button, int action,
                                int mods) {
  if (ImGui::GetIO().WantCaptureMouse)
    return;
  if (button == GLFW_MOUSE_BUTTON_LEFT)
    g_mouseLeftDown = (action == GLFW_PRESS);
  if (button == GLFW_MOUSE_BUTTON_RIGHT)
    g_mouseRightDown = (action == GLFW_PRESS);
  glfwGetCursorPos(window, &g_lastMouseX, &g_lastMouseY);
}

static void cursorPosCallback(GLFWwindow *window, double xPos, double yPos) {
  if (ImGui::GetIO().WantCaptureMouse)
    return;
  float dx = static_cast<float>(xPos - g_lastMouseX);
  float dy = static_cast<float>(yPos - g_lastMouseY);

  if (g_mouseLeftDown)
    g_camera.rotate(dx, dy);
  if (g_mouseRightDown)
    g_camera.pan(dx, dy);

  g_lastMouseX = xPos;
  g_lastMouseY = yPos;
}

// ── File dialog ────────────────────────────────────────────
std::string openFileDialog() {
#ifdef _WIN32
  char filename[MAX_PATH] = {0};
  OPENFILENAMEA ofn = {};
  ofn.lStructSize = sizeof(ofn);
  ofn.lpstrFilter = "GLB Files (*.glb)\0*.glb\0All Files (*.*)\0*.*\0";
  ofn.lpstrFile = filename;
  ofn.nMaxFile = MAX_PATH;
  ofn.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
  ofn.lpstrTitle = "Open GLB File";
  if (GetOpenFileNameA(&ofn))
    return std::string(filename);
#endif
  return "";
}

// ── Main ───────────────────────────────────────────────────
int main() {
  try {
    // Init GLFW
    if (!glfwInit())
      throw std::runtime_error("Failed to init GLFW!");
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

    GLFWwindow *window =
        glfwCreateWindow(1280, 720, "GLB Viewer - Vulkan", nullptr, nullptr);
    if (!window)
      throw std::runtime_error("Failed to create window!");

    glfwSetFramebufferSizeCallback(window, framebufferResizeCallback);
    glfwSetScrollCallback(window, scrollCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPosCallback);

    // Init Vulkan context
    VulkanContext context;
    context.init(window);

    // Init renderer
    Renderer renderer;
    renderer.init(context);

    // Init GUI
    Gui gui;
    gui.init(context, window);

    // Init camera
    g_camera.init(45.0f, 1280.0f / 720.0f, 0.01f, 1000.0f);

    // Mesh
    Mesh mesh;
    bool meshLoaded = false;

    glm::mat4 modelMatrix = glm::mat4(1.0f);

    // Main loop
    while (!glfwWindowShouldClose(window)) {
      glfwPollEvents();

      // Handle resize
      if (g_framebufferResized) {
        g_framebufferResized = false;
        context.recreateSwapChain();
        renderer.recreate();

        auto extent = context.getSwapChainExtent();
        if (extent.width > 0 && extent.height > 0) {
          g_camera.setAspectRatio(static_cast<float>(extent.width) /
                                  extent.height);
        }
        continue;
      }

      // Begin ImGui frame
      gui.newFrame();

      // Handle file open
      if (gui.wantsOpenFile()) {
        gui.clearOpenFileRequest();
        std::string filepath = openFileDialog();
        if (!filepath.empty()) {
          vkDeviceWaitIdle(context.getDevice());
          if (meshLoaded) {
            mesh.cleanup(context.getDevice());
            meshLoaded = false;
          }
          if (mesh.loadFromGLB(filepath, context)) {
            meshLoaded = true;
            g_camera.fitToModel(mesh.getCenter(), mesh.getRadius());

            std::stringstream ss;
            ss << "File: " << filepath.substr(filepath.find_last_of("/\\") + 1)
               << "\n";
            ss << "Primitives: " << mesh.getPrimitives().size() << "\n";
            ss << "Indices: " << mesh.getTotalIndexCount();
            gui.setModelInfo(ss.str().c_str());
          } else {
            gui.setModelInfo("Failed to load model!");
          }
        }
      }

      // Render
      uint32_t imageIndex;
      if (!renderer.beginFrame(imageIndex))
        continue;

      if (meshLoaded) {
        renderer.drawMesh(mesh, g_camera, modelMatrix);
      }

      gui.render(renderer.getCurrentCommandBuffer());
      renderer.endFrame(imageIndex);
    }

    vkDeviceWaitIdle(context.getDevice());

    // Cleanup
    if (meshLoaded)
      mesh.cleanup(context.getDevice());
    gui.cleanup();
    renderer.cleanup();
    context.cleanup();
    glfwDestroyWindow(window);
    glfwTerminate();

  } catch (const std::exception &e) {
    std::cerr << "FATAL: " << e.what() << std::endl;
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}
