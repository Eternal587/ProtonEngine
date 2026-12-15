# Proton Engine Specification
**THIS FILE IS UNFINISHED AND IS CURRENTLY MAINLY JUST NOTES FOR HOW I WISH TO SET THINGS UP**

## pe_vulkan.h
```
Used to load the Vulcan renderer
```
> createWindowV(width, height, name)
  Creates a Vulkan window, returns an application object
> compileShaderV(shaderSource, shadertype)
  Compiles a shader to SpirV
> initVulkan(window)
