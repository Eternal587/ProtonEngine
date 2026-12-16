
#include <iostream>

// GLFW & Vulkan
#include <vulkan/vulkan.h>
#include <stdexcept>
#include <cstdlib>

#ifndef VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME
#define VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME "VK_KHR_portability_subset"
#endif

// Strings, Text, and other basic headers
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <cstring>
#include <map>
#include <optional>

// GLM & Other Math
#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>
#include <cmath>
#include <chrono>
#include <limits>

// Audio
#include <OpenAL/OpenAL.h>

// Proton Engine Specific Headers
#include "pe_vulkan.h"

// Platform Headers
#if defined(_WIN32)
    #define GLFW_INCLUDE_VULKAN
    #define VK_USE_PLATFORM_WIN32_KHR
    #include <GLFW/glfw3.h>
    #define GLFW_EXPOSE_NATIVE_WIN32
    #include <GLFW/glfw3native.h>
    const std::string ARCH = "WIN32";
#elif defined(__linux__)
    const std::string ARCH = "LINUX";
    #define GLFW_INCLUDE_VULKAN
    #include <GLFW/glfw3.h>
#elif defined(__APPLE__)
    #define GLFW_INCLUDE_VULKAN
    #include <GLFW/glfw3.h>
    const std::string ARCH = "APPLE";
#else
#error "Architechure Platform Unknown, Proton Engine only supports Windows, MacOS, and Linux"
#endif

namespace Proton {
// Stores the main instances of objects for cleanup later
VkInstance instance
GLFWwindow* window
VkDevice device
VkQueue graphicsQueue

VkInstance createVulkanInstance(std::string applicationName, glm::vec3 appVersion) {
  // Generate the info for the applicaiton
  VkApplicationInfo appInfo();
  appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
  appInfo.pApplicationName = applicationName;
  appInfo.applicationVersion = VK_MAKE_VERSION(appVersion.x, appVersion.y, appVersion.z);
  appInfo.pEngineName = "Proton Engine Alpha";
  appInfo.engineVersion = VK_MAKE_VERSION(0, 0, 1);
  appInfo.apiVersion = VK_API_VERSION_1_0;

  // Generate the info for the Vulkan instance
  VkInstanceCreateInfo createInfo();
  createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
  createInfo.pApplicationInfo = &appInfo;

  // Grab GLFW extensions
  uint32_t glfwExtensionCount = 0;
  const char** glfwExtensions;
  
  glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
  
  createInfo.enabledExtensionCount = glfwExtensionCount;
  createInfo.ppEnabledExtensionNames = glfwExtensions;
  createInfo.enabledLayerCount = 0;

  // Todo: Add macos extensions

  VkInstance instanceL
  // Create the instance using the provided info
  if (vkCreateInstance(&createInfo, nullptr, &instanceL) != VK_SUCCESS) {
    throw std::runtime_error("failed to create instance!");
  }

  return instanceL
}

GLFWwindow* createWindow(int w, int h, std::string title) {
  glfwInit();

  // Tell GLFW to use Vulkan
  glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

  // Return the Window Object
  return glfwCreateWindow(w, h, title, nullptr, nullptr);
}

VkPhysicalDevice exposePhysicalDevice() {
  
}

VkDevice createLogicalDevice() {
  
}

bool isDeviceSuitable(VkPhysicalDevice device) {
  
}

int rateDeviceSuitability(VkPhysicalDevice device) {
    VkPhysicalDeviceProperties deviceProperties;
    VkPhysicalDeviceFeatures deviceFeatures;
    vkGetPhysicalDeviceProperties(device, &deviceProperties);
    vkGetPhysicalDeviceFeatures(device, &deviceFeatures);

    int score = 0;

    // Discrete GPUs have a significant performance advantage
    if (deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
        score += 1000;
    }

    // Maximum possible size of textures affects graphics quality
    score += deviceProperties.limits.maxImageDimension2D;

    // Application can't function without geometry shaders
    if (!deviceFeatures.geometryShader && ARCH != "APPLE") {
        return 0;
    } else if (!deviceFeatures.geometryShader && ARCH == "APPLE") {
        std::cout << "Warning: Apple Silicon devices do not support geometry shaders, Proceeding anyway\n";
    }

    return score;
}

bool checkDeviceExtensionSupport(VkPhysicalDevice device) {
  
}

QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device) {
  
}


void cleanup() {
  glfwDestroyWindow(window);

  glfwTerminate();
}
}
