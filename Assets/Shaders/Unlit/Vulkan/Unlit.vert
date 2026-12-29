#version 450

layout(push_constant, std430) uniform ConstantBuffer
{
	mat4x4 Model;
};

layout(set = 0, binding = 0) uniform UniformBufferObject
{
	mat4x4 view;
	mat4x4 projection;
	mat4x4 viewProjection;

	vec4 cameraPosition;
} CameraUBO;

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec2 inTextCoords;

layout(location = 0) out vec2 textCoords;

void main()
{
	textCoords = inTextCoords;

	vec4 worldPos = Model * vec4(inPosition, 1.0);
	gl_Position = CameraUBO.viewProjection * worldPos;
}