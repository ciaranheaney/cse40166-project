#version 410 core

layout (std140) uniform Matrices
{
    mat4 view;
    mat4 projection;
};

out vec3 viewRay;

void main()
{
    // Full-screen triangle - (0,0) (2,0) (0,2)
    vec2 uv = vec2((gl_VertexID << 1) & 2, gl_VertexID & 2);
    vec2 ndc = uv * 2.0 - 1.0;

    // Turn the screen position into a direction in world space.
    vec4 viewPoint = inverse(projection) * vec4(ndc, -1.0, 1.0);
    vec3 viewDirection = viewPoint.xyz / viewPoint.w;
    viewRay = mat3(inverse(view)) * viewDirection;

    gl_Position = vec4(ndc, 1.0, 1.0);
}
