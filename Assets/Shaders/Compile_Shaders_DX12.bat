"dxc.exe" -T vs_6_0 -E main Unlit/Unlit_VERT.hlsl -Fo Unlit/DX12/Unlit_VERT.cso
"dxc.exe" -T ps_6_0 -E main Unlit/Unlit_PIX.hlsl -Fo Unlit/DX12/Unlit_PIX.cso
"dxc.exe" -T cs_6_0 -E main HelloTriangle/HelloTriangle_COMP.hlsl -Fo HelloTriangle/DX12/HelloTriangle_COMP.cso
pause