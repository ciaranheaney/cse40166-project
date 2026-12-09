#version 410 core

layout (location = 0) in vec3 position;

layout (std140) uniform Matrices
{
    mat4 view;
    mat4 projection;
};

uniform float time;
uniform float worldSpan;
uniform sampler2D heightmap;

out vec3 worldPosition;
out vec3 worldNormal;

const float PI = 3.14159265;
const float GRAVITY = 9.8;

const float WAVE_HEIGHT = 1.6;

float sampleTerrainHeight(vec2 worldXZ)
{
    vec2 uv = (worldXZ / worldSpan) + 0.5;
    return texture(heightmap, clamp(uv, 0.0, 1.0)).r;
}

vec3 gerstnerWave(vec4 wave, vec3 p, inout vec3 tangent, inout vec3 binormal)
{
    float steepness = wave.z;
    float wavelength = wave.w;
    float k = 2.0 * PI / wavelength;
    float c = sqrt(GRAVITY / k) * 0.45;
    vec2 d = normalize(wave.xy);
    float phase = k * (dot(d, p.xz) - c * time);
    float a = steepness / k;

    float sinPhase = sin(phase);
    float cosPhase = cos(phase);

    tangent += vec3(
        -d.x * d.x * (steepness * sinPhase),
         d.x * (steepness * cosPhase),
        -d.x * d.y * (steepness * sinPhase)
    );

    binormal += vec3(
        -d.x * d.y * (steepness * sinPhase),
         d.y * (steepness * cosPhase),
        -d.y * d.y * (steepness * sinPhase)
    );

    return vec3(
        d.x * (a * cosPhase),
        a * sinPhase,
        d.y * (a * cosPhase)
    );
}

// Radial inward Gerstner wave with a directional current bias
vec3 radialShoreWave(float steepness, float wavelength, float angleOffset, vec2 currentBias, vec3 p, inout vec3 tangent, inout vec3 binormal)
{
    vec2 offsetPos = p.xz - currentBias;
    float r = length(offsetPos);
    if (r < 0.5) return vec3(0.0);

    vec2 d = -offsetPos / r;
    float k = 2.0 * PI / wavelength;
    float c = sqrt(GRAVITY / k) * 0.72;

    float angle = atan(offsetPos.y, offsetPos.x);
    float phaseWarp =
        sin(angle * 2.0 + angleOffset) * 0.85 +
        cos(angle * 4.0 - angleOffset * 1.3) * 0.45 +
        sin(angle * 7.0 + angleOffset * 0.7) * 0.25;

    float phase = k * (-r - c * time) + phaseWarp;
    float a = steepness / k;

    float sinPhase = sin(phase);
    float cosPhase = cos(phase);

    tangent += vec3(
        -d.x * d.x * (steepness * sinPhase),
         d.x * (steepness * cosPhase),
        -d.x * d.y * (steepness * sinPhase)
    );

    binormal += vec3(
        -d.x * d.y * (steepness * sinPhase),
         d.y * (steepness * cosPhase),
        -d.y * d.y * (steepness * sinPhase)
    );

    return vec3(
        d.x * (a * cosPhase),
        a * sinPhase,
        d.y * (a * cosPhase)
    );
}

void main()
{
    vec3 worldPos = position;
    float groundY = sampleTerrainHeight(worldPos.xz);
    float depth = max(-groundY, 0.0);

    float shoreFade = smoothstep(0.0, 0.55, depth);
    float deepWeight = smoothstep(0.6, 2.0, depth);
    float shoreWeight = (1.0 - smoothstep(1.2, 2.5, depth)) * shoreFade;

    // Shoreline swash
    float angle = atan(worldPos.z, worldPos.x);
    float angleVar = sin(angle * 2.0) * 0.4 + cos(angle * 5.0 + 1.2) * 0.25;
    float swashZone = 1.0 - smoothstep(0.0, 1.2, depth);
    float swashRise = (sin(time * 0.8 + angleVar) * 0.5 + 0.5) * 0.20 * swashZone;

    // Open-ocean waves - layered gerstner waves
    vec3 tDeep = vec3(0.0);
    vec3 bDeep = vec3(0.0);
    vec3 dDeep = vec3(0.0);
    dDeep += gerstnerWave(vec4( 0.96,  0.28, 0.048 * WAVE_HEIGHT, 4.80), worldPos, tDeep, bDeep);
    dDeep += gerstnerWave(vec4( 0.78,  0.62, 0.044 * WAVE_HEIGHT, 3.65), worldPos, tDeep, bDeep);
    dDeep += gerstnerWave(vec4( 0.34,  0.94, 0.040 * WAVE_HEIGHT, 2.85), worldPos, tDeep, bDeep);
    dDeep += gerstnerWave(vec4(-0.48,  0.88, 0.036 * WAVE_HEIGHT, 2.20), worldPos, tDeep, bDeep);
    dDeep += gerstnerWave(vec4( 0.89, -0.45, 0.034 * WAVE_HEIGHT, 1.75), worldPos, tDeep, bDeep);
    dDeep += gerstnerWave(vec4(-0.76,  0.65, 0.030 * WAVE_HEIGHT, 1.40), worldPos, tDeep, bDeep);
    dDeep += gerstnerWave(vec4( 0.15, -0.99, 0.028 * WAVE_HEIGHT, 1.15), worldPos, tDeep, bDeep);
    dDeep += gerstnerWave(vec4(-0.92, -0.39, 0.026 * WAVE_HEIGHT, 0.98), worldPos, tDeep, bDeep);
    dDeep += gerstnerWave(vec4( 0.61,  0.79, 0.024 * WAVE_HEIGHT, 0.85), worldPos, tDeep, bDeep);
    dDeep += gerstnerWave(vec4(-0.29, -0.96, 0.022 * WAVE_HEIGHT, 0.76), worldPos, tDeep, bDeep);
    dDeep += gerstnerWave(vec4( 0.98, -0.18, 0.020 * WAVE_HEIGHT, 0.70), worldPos, tDeep, bDeep);
    dDeep += gerstnerWave(vec4(-0.67, -0.74, 0.018 * WAVE_HEIGHT, 0.65), worldPos, tDeep, bDeep);

    // Radial shore waves with a current bias
    vec2 current = vec2(-1.2, -0.8);
    vec3 tShore = vec3(0.0);
    vec3 bShore = vec3(0.0);
    vec3 dShore = vec3(0.0);
    dShore += radialShoreWave(0.065 * WAVE_HEIGHT, 3.10, 0.0, current * 1.2, worldPos, tShore, bShore);
    dShore += radialShoreWave(0.055 * WAVE_HEIGHT, 2.25, 1.4, current * 1.0, worldPos, tShore, bShore);
    dShore += radialShoreWave(0.045 * WAVE_HEIGHT, 1.65, 2.8, current * 0.8, worldPos, tShore, bShore);
    dShore += radialShoreWave(0.036 * WAVE_HEIGHT, 1.20, 4.1, current * 0.6, worldPos, tShore, bShore);
    dShore += radialShoreWave(0.028 * WAVE_HEIGHT, 0.85, 5.3, current * 0.4, worldPos, tShore, bShore);
    dShore += radialShoreWave(0.020 * WAVE_HEIGHT, 0.58, 6.7, current * 0.2, worldPos, tShore, bShore);
    dShore += gerstnerWave(vec4(0.25, 0.12, 0.045 * WAVE_HEIGHT, 2.80), worldPos, tShore, bShore);
    dShore += gerstnerWave(vec4(0.15, 0.24, 0.035 * WAVE_HEIGHT, 1.90), worldPos, tShore, bShore);

    vec3 p = worldPos + dDeep * deepWeight + dShore * shoreWeight;
    p.y += swashRise;

    vec3 tangent = vec3(1.0, 0.0, 0.0) + tDeep * deepWeight + tShore * shoreWeight;
    vec3 binormal = vec3(0.0, 0.0, 1.0) + bDeep * deepWeight + bShore * shoreWeight;

    worldPosition = p;
    worldNormal = normalize(cross(binormal, tangent));

    gl_Position = projection * view * vec4(p, 1.0);
}
