#version 410 core

in vec3 viewRay;

out vec4 fragColor;

uniform vec3 sunDirection;
uniform vec3 moonDirection;
uniform vec3 sunColor;
uniform vec3 moonColor;
uniform vec3 skyZenith;
uniform vec3 skyHorizon;
uniform float starVisibility;

const float SIZE = cos(radians(1.5));

float randomFloatFromCell(vec3 cell)
{
    cell = fract(cell * 0.3183099 + vec3(0.71, 0.113, 0.419));
    cell *= 17.0;
    return fract(cell.x * cell.y * cell.z * (cell.x + cell.y + cell.z));
}

float starBrightness(vec3 dir)
{
    vec3 gridPos = dir * 120.0;
    vec3 cellId = floor(gridPos);
    vec3 cellPos = fract(gridPos) - 0.5;

    float hasStar = step(0.985, randomFloatFromCell(cellId));
    float starSize = mix(0.10, 0.28, randomFloatFromCell(cellId + 7.3));

    return hasStar * (1.0 - smoothstep(0.0, starSize, length(cellPos)));
}

void main()
{
    vec3 viewDir = normalize(viewRay);
    float height = clamp(viewDir.y, 0.0, 1.0);
    vec3 skyColor = mix(skyHorizon, skyZenith, pow(height, 0.6));
    float aboveHorizon = smoothstep(-0.02, 0.04, viewDir.y);

    skyColor += starVisibility * vec3(0.9, 0.95, 1.0) * starBrightness(viewDir) * smoothstep(0.0, 0.15, viewDir.y);

    float sunDot = max(dot(viewDir, normalize(sunDirection)), 0.0);
    float sunDisc = smoothstep(SIZE, SIZE + 0.0003, sunDot);
    float sunGlow = pow(sunDot, 128.0) * 0.55 + pow(sunDot, 64.0) * 0.12;
    skyColor += sunColor * (sunDisc * 1.6 + sunGlow) * aboveHorizon;

    float moonDot = max(dot(viewDir, normalize(moonDirection)), 0.0);
    float moonDisc = smoothstep(SIZE, SIZE + 0.0002, moonDot);
    float moonGlow = pow(moonDot, 256.0) * 0.35 + pow(moonDot, 16.0) * 0.05;
    skyColor += moonColor * (moonDisc * 1.4 + moonGlow) * aboveHorizon;

    fragColor = vec4(skyColor, 1.0);
}