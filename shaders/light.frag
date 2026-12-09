#version 410 core

in vec2 texCoord;

out vec4 fragColor;

uniform sampler2D gAlbedo;
uniform sampler2D gNormal;
uniform sampler2D gPosition;
uniform sampler2D shadowMap;

uniform mat4 lightViewProjection;
uniform float shadowMapSize;

uniform vec3 lightDirection;
uniform vec3 lightColor;
uniform vec3 ambientSky;
uniform vec3 ambientGround;

uniform vec3 viewPosition;

float calculateShadow(vec3 worldPosition, vec3 normal)
{
    vec4 lightPosition = lightViewProjection * vec4(worldPosition, 1.0);

    vec3 projected = lightPosition.xyz / lightPosition.w;
    projected = projected * 0.5 + 0.5;

    if (projected.z < 0.0 || projected.z > 1.0 ||
        projected.x < 0.0 || projected.x > 1.0 ||
        projected.y < 0.0 || projected.y > 1.0)
    {
        return 1.0;
    }

    float facing = clamp(dot(normal, lightDirection), 0.0, 1.0);
    float bias = max(0.0015 * (1.0 - facing), 0.0003);

    float texelSize = 1.0 / shadowMapSize;
    float lit = 0.0;

    // PCF soft shadows
    for (int x = -1; x <= 1; ++x)
    {
        for (int y = -1; y <= 1; ++y)
        {
            float closestDepth = texture(shadowMap, projected.xy + vec2(x, y) * texelSize).r;

            if (projected.z - bias <= closestDepth)
            {
                lit += 1.0;
            }
        }
    }

    return lit / 9.0;
}

void main()
{
    vec4 positionData = texture(gPosition, texCoord);

    if (positionData.a < 0.5) discard;

    vec3 albedo = texture(gAlbedo, texCoord).rgb;
    vec3 normal = normalize(texture(gNormal, texCoord).xyz);
    vec3 worldPosition = positionData.xyz;

    vec3 lightDir = normalize(lightDirection);
    vec3 viewDir = normalize(viewPosition - worldPosition);
    vec3 halfwayDir = normalize(lightDir + viewDir);

    float diffuse = max(dot(normal, lightDir), 0.0);
    float specular = pow(max(dot(normal, halfwayDir), 0.0), 32.0);

    float shadow = calculateShadow(worldPosition, normal);
    vec3 ambient = mix(ambientGround, ambientSky, normal.y * 0.5 + 0.5);
    vec3 lighting = ambient + lightColor * diffuse * shadow + lightColor * 0.15 * specular * shadow;

    fragColor = vec4(albedo * lighting, 1.0);
}
