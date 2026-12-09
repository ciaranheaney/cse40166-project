#version 410 core

in vec3 worldPosition;
in vec3 worldNormal;

out vec4 fragColor;

uniform vec3 viewPosition;
uniform float time;
uniform float worldSpan;
uniform sampler2D heightmap;

uniform vec3 lightDirection;
uniform vec3 lightColor;
uniform vec3 ambientSky;
uniform vec3 ambientGround;
uniform vec3 skyReflection;

uniform float fogStart;
uniform float fogEnd;
uniform vec3 fogColor;

const vec3 SHALLOW_WATER = vec3(0.08, 0.52, 0.62);
const vec3 DEEP_WATER = vec3(0.02, 0.20, 0.38);
const vec3 FOAM_COLOR = vec3(0.95, 0.98, 1.00);

float sampleTerrainHeight(vec2 worldXZ)
{
    vec2 uv = (worldXZ / worldSpan) + 0.5;
    return texture(heightmap, clamp(uv, 0.0, 1.0)).r;
}

void main()
{
    float groundY = sampleTerrainHeight(worldPosition.xz);
    float waterDepth = worldPosition.y - groundY;

    if (waterDepth <= 0.0)
    {
        discard;
    }

    vec3 normal = normalize(worldNormal);
    vec3 lightDir = normalize(lightDirection);
    vec3 viewDir = normalize(viewPosition - worldPosition);

    float diff = max(dot(normal, lightDir), 0.0);
    vec3 ambient = mix(ambientGround, ambientSky, normal.y * 0.5 + 0.5);
    vec3 lightTerm = ambient + lightColor * diff;

    vec3 halfDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfDir), 0.0), 512.0) * 1.4;
    float fresnel = pow(1.0 - max(dot(viewDir, normal), 0.0), 3.0);

    float depthFactor = clamp(waterDepth / 1.5, 0.0, 1.0);
    vec3 waterBody = mix(SHALLOW_WATER, DEEP_WATER, depthFactor);
    vec3 color = mix(waterBody, skyReflection, fresnel * 0.55);
    
    color = color * lightTerm + lightColor * spec;

    float alpha = mix(0.60, 0.88, depthFactor);
    alpha = clamp(alpha + fresnel * 0.45 + spec * 0.5, 0.0, 0.98);

    float shoreBoost = mix(0.5, 0.4, depthFactor);
    float crestFoam = smoothstep(0.045, 0.12, worldPosition.y * shoreBoost);

    float edgeNoise = sin(worldPosition.x * 6.0 + time * 1.1) * cos(worldPosition.z * 6.0 - time * 0.9) * 0.005;
    float shoreFoam = (1.0 - smoothstep(0.02, 0.12, waterDepth + edgeNoise)) * 0.85;

    float totalFoam = max(crestFoam * 0.80, shoreFoam);
    color = mix(color, FOAM_COLOR * lightTerm, totalFoam);
    alpha = clamp(alpha + totalFoam * 0.45, 0.0, 0.98);

    float fog = smoothstep(fogStart, fogEnd, length(worldPosition.xz));
    color = mix(color, fogColor, fog);
    alpha = mix(alpha, 1.0, fog);

    fragColor = vec4(color, alpha);
}
