"dxc.exe" -spirv -D VULKAN -T vs_6_0 -E main -fspv-target-env=vulkan1.3 Unlit/Unlit_VERT.hlsl -Fo Unlit/VK/Unlit_VERT.spv
"dxc.exe" -spirv -D VULKAN -T ps_6_0 -E main -fspv-target-env=vulkan1.3 Unlit/Unlit_PIX.hlsl -Fo Unlit/VK/Unlit_PIX.spv
"dxc.exe" -spirv -D VULKAN -T cs_6_0 -E main -fspv-target-env=vulkan1.3 HelloTriangle/HelloTriangle_COMP.hlsl -Fo HelloTriangle/VK/HelloTriangle_COMP.spv
pause