// pe_Vulkan.h
// Loads Vulkan into the current project or falls back to OpenGL
#pragma once
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>
#include <vector>

// Stored values
namespace Proton {
  struct QueueFamilyIndices {
      uint32_t graphicsFamily;
  };

  // Stores the given instances for cleanup later
  std::vector<VkInstance> instances
  std::vector<GLFWwindow*> windows
  std::vector<VkDevice> devices
  std::vector<VkQueue> graphicsQueues
  
  // Initlization & Device
  // Creates A VkInstance object, initalizing Vulkan, then returns the following instance
  VkInstance createVulkanInstance()
  /*Creates a GLFW Window and returns it
  w: Width of the window on init
  h: Height of the window on init
  title: title of the window on init*/
  GLFWwindow* createWindow(int w, int h, std::string title)
  /*Finds the most suitable physical device and returns
  EX: Choose Decrite GPU over Integrated Graphics*/
  VkPhysicalDevice exposePhysicalDevice()
  // Creates a Logical Device from compute
  VkDevice createLogicalDevice()
  // Checks whether a physical device is suitable
  bool isDeviceSuitable(VkPhysicalDevice device)
  // Checks the extension support of any given VkPhysicalDevice
  bool checkDeviceExtensionSupport(VkPhysicalDevice device);
  // Finds the Queue Families of any given VkPhysicalDevice
  QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device);
  
  
  // Cleanup Functions
  // Cleans up all existing instances, windows, devices, etc
  void cleanup()
}

