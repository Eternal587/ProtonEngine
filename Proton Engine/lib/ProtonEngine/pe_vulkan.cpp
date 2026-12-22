// Key Libs
#include <iostream>

// GLFW & Vulkan
#include <vulkan/vulkan.h>
#include <stdexcept>
#include <cstdlib>
#include <vulkan/vulkan_core.h>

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
#include <set>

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
    #define GLFW_EXPOSE_NATIVE_X11
    #define GLFW_EXPOSE_NATIVE_WAYLAND
    #include <GLFW/glfw3native.h>
#elif defined(__APPLE__)
    #define GLFW_INCLUDE_VULKAN
    #include <GLFW/glfw3.h>
    const std::string ARCH = "APPLE";
#else
#error "Proton Engine currently only supports Windows, MacOS, and Linux"
#endif

namespace Proton {

bool QueueFamilyIndices::isComplete() {
    return graphicsFamily.has_value() && presentFamily.has_value();
}

VkInstance instance = VK_NULL_HANDLE;
GLFWwindow* window = nullptr;
VkDevice device = VK_NULL_HANDLE;
VkPhysicalDevice physicalDevice = VK_NULL_HANDLE;
VkQueue graphicsQueue = VK_NULL_HANDLE;
VkQueue presentQueue = VK_NULL_HANDLE;
VkSurfaceKHR surface = VK_NULL_HANDLE;

void initProtonVk(int w, int h, std::string title, std::string appName, glm::vec3 appVersion) {
    createWindow(w, h, title);
    createVulkanInstance(appName, appVersion);

    createWindowSurface(instance, window);
    
    exposePhysicalDevice(instance);
    createLogicalDevice(physicalDevice);
}

VkSurfaceKHR createWindowSurface(VkInstance instance, GLFWwindow* window) {
    VkSurfaceKHR surfaceL = VK_NULL_HANDLE;
    if (glfwCreateWindowSurface(instance, window, nullptr, &surfaceL) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create window surface!");
    }
    if (surface == VK_NULL_HANDLE) {
        surface = surfaceL;
    }
    return surfaceL;
}

VkInstance createVulkanInstance(std::string applicationName, glm::vec3 appVersion) {
    // Generate the info for the applicaiton
    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.pApplicationName = applicationName.c_str();
    appInfo.applicationVersion = VK_MAKE_VERSION(appVersion.x, appVersion.y, appVersion.z);
    appInfo.pEngineName = "Proton Engine Alpha";
    appInfo.engineVersion = VK_MAKE_VERSION(0, 0, 1);
    appInfo.apiVersion = VK_API_VERSION_1_0;
    
    // Generate the info for the Vulkan instance
    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;
    
    // Grab GLFW extensions
    uint32_t glfwExtensionCount = 0;
    const char** glfwExtensions;

     std::vector<const char*> requiredExtensions;
    
    glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
    
    createInfo.enabledExtensionCount = glfwExtensionCount;
    createInfo.ppEnabledExtensionNames = glfwExtensions;
    createInfo.enabledLayerCount = 0;
    
    for(uint32_t i = 0; i < glfwExtensionCount; i++) {
        requiredExtensions.emplace_back(glfwExtensions[i]);
    }
    
    if (ARCH == "APPLE") {
        // REQUIRED EXTENSIONS FOR USING MOLTENVK - APPLE VULKAN PORTABILITY
        requiredExtensions.emplace_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
        createInfo.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;
    }
    
    createInfo.enabledExtensionCount = static_cast<uint32_t>(requiredExtensions.size());
    createInfo.ppEnabledExtensionNames = requiredExtensions.data();
    
    uint32_t extensionCount = 0;
    vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, nullptr);
    std::vector<VkExtensionProperties> extensions(extensionCount);
    vkEnumerateInstanceExtensionProperties(nullptr, &extensionCount, extensions.data());
    
    std::cout << "Available Extesnions:\n";
    
    for (const auto& extension : extensions) {
        std::cout << '\t' << extension.extensionName << '\n';
    }
    
    VkInstance instanceL;
    // Create the instance using the provided info
    if (vkCreateInstance(&createInfo, nullptr, &instanceL) != VK_SUCCESS) {
    throw std::runtime_error("failed to create instance!");
    }

    if (instance == VK_NULL_HANDLE) {
        instance = instanceL;
    }
    
    return instanceL;
}

GLFWwindow* createWindow(int w, int h, std::string title) {
    glfwInit();
    
    // Tell GLFW to use Vulkan
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    
    // Return the Window Object
    GLFWwindow* windowL = glfwCreateWindow(w, h, title.c_str(), nullptr, nullptr);

    if (window == nullptr) {
        window = windowL;
    }
    
    return windowL;
}

VkPhysicalDevice exposePhysicalDevice(VkInstance instanceL) {
    VkPhysicalDevice physicalDeviceL = VK_NULL_HANDLE;
    uint32_t deviceCount = 0;
    vkEnumeratePhysicalDevices(instanceL, &deviceCount, nullptr);
    
    if (deviceCount == 0) {
        throw std::runtime_error("Failed to find GPUs with Vulkan Support!");
    }

    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(instanceL, &deviceCount, devices.data());

    for (const auto& device : devices) {
        if (isDeviceSuitable(device)) {
            physicalDeviceL = device;
            break;
        }
    }

    std::multimap<int, VkPhysicalDevice> candidates;
    for (const auto& device : devices) {
        int score = rateDeviceSuitability(device);
        candidates.insert(std::make_pair(score, device));
    }

    if (candidates.rbegin()->first > 0) {
        physicalDeviceL = candidates.rbegin()->second;
    } else {
        throw std::runtime_error("Failed to find a suitable GPU!");
    }

    if (physicalDevice == nullptr) {
        physicalDevice = physicalDeviceL;
    }

    return physicalDeviceL;
}

static const std::vector<const char*> requiredDeviceExtensions = {
#ifdef __APPLE__
   VK_KHR_PORTABILITY_SUBSET_EXTENSION_NAME,
#endif
VK_KHR_SWAPCHAIN_EXTENSION_NAME
};

bool checkDeviceExtensionSupport(VkPhysicalDevice device) {
    uint32_t extensionCount = 0;
    vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);
    std::vector<VkExtensionProperties> availableExtensions(extensionCount);
    vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, availableExtensions.data());

    for (const char* required : requiredDeviceExtensions) {
        bool found = false;
        for (const auto& ext : availableExtensions) {
            if (strcmp(required, ext.extensionName) == 0) {
                found = true;
                break;
            }
        }
        if (!found) return false;
    }
    return true;
}

VkDevice createLogicalDevice(VkPhysicalDevice physicalDeviceL) {
    VkDevice deviceL;
    QueueFamilyIndices indices = findQueueFamilies(physicalDeviceL);

    // Create info for all queues on device
    std::vector<VkDeviceQueueCreateInfo> queueCreateInfos;
    std::set<uint32_t> uniqueQueueFamilies = {indices.graphicsFamliy.value(), indices.presentFamily.value()};

    float queuePriority = 1.0f;
    for (uint32_t queueFamily : uniqueQueueFamilies) {
        VkDeviceQueueCreateInfo queueCreateInfo{}
        queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        queueCreateInfo.queueFamilyIndex = indices.graphicsFamily.value();
        queueCreateInfo.queueCount = 1;
        queueCreateInfo.pQueuePriorities = &queuePriority;
        queueCreateInfos.push_back(queueCreateInfo);
    }

    VkPhysicalDeviceFeatures deviceFeatures{};

    VkDeviceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;

    createInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos.size());
    createInfo.pQueueCreateInfos = queueCreateInfos.data();
    
    createInfo.pEnabledFeatures = &deviceFeatures;

    createInfo.enabledExtensionCount = static_cast<uint32_t>(requiredDeviceExtensions.size());
    createInfo.ppEnabledExtensionNames = deviceExtensions.empty() ? nullptr : requiredDeviceExtensions.data();

    if (vkCreateDevice(physicalDeviceL, &createInfo, nullptr, &deviceL) != VK_SUCCESS) {
        throw std::runtime_error("Failed to create logical device!");
    }
    vkGetDeviceQueue(deviceL, indices.graphicsFamily.value(), 0, &graphicsQueue);
    vkGetDeviceQueue(deviceL, indices.presentFamily.value(), 0, &presentQueue);

    if (device == nullptr) {
        device = deviceL;
    }
    
    return deviceL;
}

bool isDeviceSuitable(VkPhysicalDevice device) {
    VkPhysicalDeviceProperties deviceProperties;
    VkPhysicalDeviceFeatures deviceFeatures;
    vkGetPhysicalDeviceProperties(device, &deviceProperties);
    vkGetPhysicalDeviceFeatures(device, &deviceFeatures);
    QueueFamilyIndices indices = findQueueFamilies(device);
    
    if (indices.graphicsFamily == std::numeric_limits<uint32_t>::max()) {
        std::cout << "Device Name: " << deviceProperties.deviceName << " - Rejected (No Graphics Queue)\n";
        return false;
    }

    // Accept other GPUS (incliuding integrated) including on Apple Silicon 
    bool typeOkay =
        deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU ||
        deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU ||
        deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU ||
        deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_OTHER;

    if (!typeOkay) {
        std::cout << "Device Name: " << deviceProperties.deviceName << " - Rejected (Unsupported Device Type)\n";
        return false;
    }

    // Require geometry shader support (except for on Apple Silicon)
    if (ARCH != "APPLE" && !deviceFeatures.geometryShader) {
        std::cout << "Device Name: " << deviceProperties.deviceName << " - Rejected (No Geometry Shader Support)\n";
        return false;
    } else if (ARCH == "APPLE" && !deviceFeatures.geometryShader) {
        std::cout << "Device Name: " << deviceProperties.deviceName << "\n";
        std::cout << "Warning: Apple Silicon devices do not support geometry shaders, Proceeding anyway\n";
    }

    // Check for MoltenVK portability subset support on Apple Silicon
    if (ARCH == "APPLE" && !checkDeviceExtensionSupport(device)) {
        std::cout << "Device Name: " << deviceProperties.deviceName << " - Rejected (Missing Required Extensions for Apple Silicon)\n";
        return false;
    }
    return true;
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

QueueFamilyIndices findQueueFamilies(VkPhysicalDevice device) {
    QueueFamilyIndices indices;
    
    uint32_t queueFamilyCount = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);

    std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());

    int i = 0;
    for (const auto& queueFamily : queueFamilies) {
        VkBool32 presentSupport = false;
        vkGetPhysicalDeviceSurfaceSupportKHR(device, i, surface, &presentSupport);

        if (presentSupport) {
            indices.presentFamily = i;
        }
        
        if (queueFamily.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
            indices.graphicsFamily = i;
            break;
        }
        i++;
    }

    return indices;
}

SwapChainSupportDetails querySwapChainSupport(VkPhysicalDevice device) {
    SwapChainSupportDetails details;

    vkGetPhysicalDeviceSurfaceCapabilitiesKHR(device, surface, &device.capabilities);

    uint32_t formatCount;
    
    
    return details;
}


void cleanup() {
    vkDestroySurfaceKHR(instance, surface, nullptr);
    vkDestroyInstance(instance, nullptr);
    glfwDestroyWindow(window);
    vkDestroyDevice(device, nullptr);
    glfwTerminate();
}
}
