#version 410 core

layout(location = 0) out vec4 shadowMap;

void main()
{
    shadowMap = vec4(vec3(gl_FragCoord.z), 1.0);
}