#version 410 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 4) in vec2 texCoord;

layout(std140) uniform Matrices
{
    mat4 view;
    mat4 projection;
};

uniform mat4 model;

out vec3 worldPosition;
out vec3 worldNormal;
out vec2 uv;

void main()
{
    vec4 worldPos = model * vec4(position, 1.0);

    worldPosition = worldPos.xyz;
    worldNormal = mat3(transpose(inverse(model))) * normal;
    uv = texCoord;

    gl_Position = projection * view * worldPos;
}
