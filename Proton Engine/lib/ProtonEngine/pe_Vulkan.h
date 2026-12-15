// pe_Vulkan.h
// Loads Vulkan into the current project or falls back to OpenGL
#pragma once
#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>

// Initlization & Device
VkInstance initVulkan()
/*
Creates A VkInstance object, initalizing Vulkan, then returns the following instance
*/
GLFWwindow* createWindow(int w, int h, std::string title)
/*
Creates a GLFW Window and returns it
w: Width of the window on init
h: Height of the window on init
title: title of the window on init
*/
VkPhysicalDevice exposePhysicalDevice()
/*
Finds the most suitable physical device and returns
EX: Choose Decrite GPU over Integrated Graphics
*/
VkDevice createLogicalDevice()
/*
Creates A Logical Device for compute
*/

// Cleanup Function
