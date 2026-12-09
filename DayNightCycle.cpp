#include "DayNightCycle.hpp"


DayNightCycle::DayNightCycle(float cycleLengthSeconds, float startHour)
    : cycleSeconds(cycleLengthSeconds), hour(startHour)
{
    updateState();
}


void DayNightCycle::update(float deltaTime)
{
    if (!paused)
    {
        advanceHours(deltaTime / cycleSeconds * 24.0f);
    }
}


void DayNightCycle::advanceHours(float hours)
{
    hour = std::fmod(hour + hours, 24.0f);
    if (hour < 0.0f) hour += 24.0f;

    updateState();
}


void DayNightCycle::updateState()
{
    // Sunrise at 6:00, noon at 12:00, sunset at 18:00.
    float angle = (hour - 6.0f) / 24.0f * TWO_PI;

    state.sunDirection = glm::normalize(EAST * std::cos(angle) + NOON_AXIS * std::sin(angle));
    state.moonDirection = -state.sunDirection;

    float sunHeight = state.sunDirection.y;
    float moonHeight = state.moonDirection.y;

    float dayAmount = smoothstep(-0.10f, 0.30f, sunHeight);
    float twilight = smoothstep(-0.25f, 0.0f, sunHeight) * (1.0f - smoothstep(0.0f, 0.35f, sunHeight));

    float sunBrightness = smoothstep(0.0f, 0.20f, sunHeight);
    float moonBrightness = smoothstep(0.0f, 0.20f, moonHeight) * MOON_BRIGHTNESS;

    state.sunColor = glm::mix(SUN_HORIZON_COLOR, SUN_NOON_COLOR, smoothstep(0.0f, 0.45f, sunHeight));
    state.moonColor = MOON_COLOR;

    if (sunHeight >= 0.0f)
    {
        state.lightDirection = state.sunDirection;
        state.lightColor = state.sunColor * sunBrightness;
    }
    else
    {
        state.lightDirection = state.moonDirection;
        state.lightColor = state.moonColor * moonBrightness;
    }

    state.ambientSky = glm::mix(NIGHT_AMBIENT_SKY, DAY_AMBIENT_SKY, dayAmount);
    state.ambientGround = glm::mix(NIGHT_AMBIENT_GROUND, DAY_AMBIENT_GROUND, dayAmount);
    state.ambientSky = glm::mix(state.ambientSky, TWILIGHT_AMBIENT, twilight * 0.35f);

    state.skyZenith = glm::mix(NIGHT_ZENITH, DAY_ZENITH, dayAmount);
    state.skyZenith = glm::mix(state.skyZenith, TWILIGHT_ZENITH, twilight * 0.5f);

    state.skyHorizon = glm::mix(NIGHT_HORIZON, DAY_HORIZON, dayAmount);
    state.skyHorizon = glm::mix(state.skyHorizon, TWILIGHT_HORIZON, twilight);

    state.starVisibility = 1.0f - smoothstep(-0.20f, 0.05f, sunHeight);
}


glm::vec4 DayNightCycle::getClearColor() const
{
    return glm::vec4(glm::mix(state.skyZenith, state.skyHorizon, 0.5f), 1.0f);
}

float DayNightCycle::smoothstep(float edge0, float edge1, float x)
{
    float t = glm::clamp((x - edge0) / (edge1 - edge0), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}
