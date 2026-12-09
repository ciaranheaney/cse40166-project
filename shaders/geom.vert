#version 410 core

layout(location = 0) in vec3 position;
layout(location = 1) in vec3 normal;
layout(location = 2) in vec3 tangent;
layout(location = 3) in vec3 bitangent;
layout(location = 4) in vec2 texCoord;

layout(std140) uniform Matrices
{
    mat4 view;
    mat4 projection;
};

uniform mat4 model;

out vec3 worldPosition;
out vec3 worldNormal;
out vec3 worldTangent;
out vec3 worldBitangent;
out vec2 propUV;

void main()
{
    vec4 worldPos = model * vec4(position, 1.0);
    mat3 normalMatrix = transpose(inverse(mat3(model)));

    worldPosition = worldPos.xyz;
    worldNormal = normalize(normalMatrix * normal);
    worldTangent = normalize(normalMatrix * tangent);
    worldBitangent = normalize(normalMatrix * bitangent);
    propUV = texCoord;

    gl_Position = projection * view * worldPos;
}
