#version 410 core

in vec3 worldPosition;
in vec3 worldNormal;
in vec3 worldTangent;
in vec3 worldBitangent;
in vec2 propUV;

layout(location = 0) out vec4 outAlbedo;
layout(location = 1) out vec4 outNormal;
layout(location = 2) out vec4 outPosition;

uniform bool isTerrain;
uniform bool useNormalMap;

uniform float worldSpan;

uniform sampler2D heightmap;
uniform sampler2D sandTexture;
uniform sampler2D sandNormalMap;
uniform sampler2D propAlbedo;
uniform sampler2D propNormalMap;

const float SAND_TILE_SIZE = 4.0;
const float NORMAL_TILE_SIZE = 4.0;
const float NORMAL_STRENGTH = 2.0;

vec3 shadeTerrain(vec2 terrainUV)
{
    float terrainHeight = texture(heightmap, terrainUV).r;
    
    vec3 sand = texture(sandTexture, worldPosition.xz / SAND_TILE_SIZE).rgb;
    vec3 wetSand = sand * vec3(0.62, 0.67, 0.70);

    float wetness = clamp(1.0 - max(terrainHeight, 0.0) * 0.7, 0.0, 0.65);
    vec3 albedo = mix(sand, wetSand, wetness);

    if (terrainHeight < 0.0)
    {
        float depth = clamp(-terrainHeight / 4.5, 0.0, 1.0);
        albedo *= mix(vec3(0.8), vec3(0.35, 0.75, 0.90), depth);
        albedo = mix(albedo, vec3(0.015, 0.14, 0.22), depth * 0.50);
    }

    return albedo;
}

void main()
{
    vec3 albedo;
    vec3 normal = normalize(worldNormal);

    if (isTerrain)
    {
        vec2 terrainUV = worldPosition.xz / worldSpan + 0.5;
        albedo = shadeTerrain(terrainUV);

        vec3 N = normal;
        vec3 T = normalize(vec3(1.0, 0.0, 0.0) - N * N.x);
        vec3 B = cross(N, T);
        vec3 tangentNormal = texture(sandNormalMap, worldPosition.xz / NORMAL_TILE_SIZE).rgb * 2.0 - 1.0;
        tangentNormal.xy *= NORMAL_STRENGTH;
        normal = normalize(mat3(T, B, N) * normalize(tangentNormal));
    }
    else
    {
        albedo = texture(propAlbedo, propUV).rgb;

        if (useNormalMap)
        {
            vec3 N = normal;
            vec3 T = normalize(worldTangent - N * dot(N, worldTangent));
            vec3 B = cross(N, T);
            if (dot(B, worldBitangent) < 0.0) B = -B;

            vec3 tangentNormal = texture(propNormalMap, propUV).rgb * 2.0 - 1.0;
            normal = normalize(mat3(T, B, N) * tangentNormal);
        }
    }

    outAlbedo = vec4(albedo, 1.0);
    outNormal = vec4(normal, 1.0);
    outPosition = vec4(worldPosition, 1.0);
}
