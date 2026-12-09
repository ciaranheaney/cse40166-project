#version 410 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec2 uv;

out vec4 fragColor;

uniform sampler2D albedo;
uniform vec3 lightPosition;
uniform bool isSun;

void main()
{
    vec3 color = texture(albedo, uv).rgb;

    // The sun emits light rather than receiving it
    if (isSun)
    {
        fragColor = vec4(color, 1.0);
        return;
    }

    vec3 normal = normalize(worldNormal);
    vec3 lightDir = normalize(lightPosition - worldPosition);

    float diffuse = max(dot(normal, lightDir), 0.0);
    vec3 lighting = vec3(0.12) + vec3(diffuse);

    fragColor = vec4(color * lighting, 1.0);
}
