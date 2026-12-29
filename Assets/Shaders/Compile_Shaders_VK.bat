"%VULKAN_SDK%\Bin\glslc.exe" HelloTriangle/HelloTriangle.comp -o HelloTriangle/HelloTriangle.comp.spv

"%VULKAN_SDK%\Bin\glslc.exe" Unlit/Vulkan/Unlit.vert -o Unlit/Vulkan/Unlit.vert.spv
"%VULKAN_SDK%\Bin\glslc.exe" Unlit/Vulkan/Unlit.frag -o Unlit/Vulkan/Unlit.frag.spv
pause