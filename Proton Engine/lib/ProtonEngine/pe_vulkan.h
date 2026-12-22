// pe_Vulkan.h
// Loads Vulkan into the current project or falls back to OpenGL
#pragma once
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <string.h>
#include <optional>

// Stored values
namespace Proton {
  // Gives these object globally
  extern VkInstance instance;
  extern GLFWwindow* window;
  extern VkDevice device;
  extern VkPhysicalDevice physicalDevice;
  extern VkQueue graphicsQueue;
  extern VkSurfaceKHR surface;
  extern VkQueue presentQueue;

  // Used for containing info for Queue Families
  struct QueueFamilyIndices {
      std::optional<uint32_t> graphicsFamily;
      std::optional<uint32_t> presentFamily;

      bool isComplete();
  };

  // Used for containing info for Swap Chains
  struct SwapChainSupportDetails {
      VkSurfaceCapabilitiesKHR capabilities;
      std::vector<VkSurfaceFormatKHR> formats;
      std::vector<VkPresentModeKHR> presentModes;
  };
  
  // Initlization & Device
  // Creates A VkInstance object, initalizing Vulkan, then returns the following instance
  VkInstance createVulkanInstance(std::string applicationName, glm::vec3 appVersion);
  /*Creates a GLFW Window and returns it
  w: Width of the window on init
  h: Height of the window on init
  title: title of the window on init*/
  GLFWwindow* createWindow(int w, int h, std::string title);
  /*Finds the most suitable physical device and returns
  EX: Choose Decrite GPU over Integrated Graphics*/
  VkPhysicalDevice exposePhysicalDevice(VkInstance instanceL);
  // Creates a Logical Device from compute
  VkDevice createLogicalDevice(VkPhysicalDevice physicalDeviceL);
  // Checks the extension support of any given VkPhysicalDevice
  bool checkDeviceExtensionSupport(VkPhysicalDevice device);
  // Finds the Queue Families of any given VkPhysicalDevice
  QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);
  // Checks if any given physical device is suitable
  bool isDeviceSuitable(VkPhysicalDevice device);
  // Rates the device suitablity (using factors such as being descrite)
  int rateDeviceSuitability(VkPhysicalDevice device);
  // Creates a window surface to work with
  VkSurfaceKHR createWindowSurface(VkInstance instance, GLFWwindow* window);

  // Auto initalizes a Vulkan Session
  void initProtonVk(int w, int h, std::string title, std::string appName, glm::vec3 appVersion);

  
  // Cleanup Functions
  // Cleans up all existing instances, windows, devices, etc
  void cleanup();
}
