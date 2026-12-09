#ifndef __DAYNIGHTCYCLE_HPP__
#define __DAYNIGHTCYCLE_HPP__

#include <cmath>
#include <glm/glm.hpp>

struct LightState
{
    glm::vec3 sunDirection;
    glm::vec3 moonDirection;

    glm::vec3 lightDirection;
    glm::vec3 lightColor;

    glm::vec3 ambientSky;
    glm::vec3 ambientGround;

    glm::vec3 skyZenith;
    glm::vec3 skyHorizon;
    glm::vec3 sunColor;
    glm::vec3 moonColor;

    // 0 -> day, 1 -> full night
    float starVisibility;
};


class DayNightCycle
{
    public:
        DayNightCycle(float cycleSeconds = 120.0f, float startHour = 9.0f);

        void update(float deltaTime);

        void togglePaused() { paused = !paused; }
        bool isPaused() const { return paused; }
        void advanceHours(float hours);

        float getHour() const { return hour; }
        const LightState& getState() const { return state; }

        // Color to clear the screen with before the sky is drawn.
        glm::vec4 getClearColor() const;

    private:
        const float TWO_PI = 6.28318530718f;

        const glm::vec3 EAST = glm::vec3(0.0f, 0.0f, 1.0f);
        const glm::vec3 NOON_AXIS = glm::vec3(0.0f, 1.0f, -0.35f);

        // Light colors
        const glm::vec3 SUN_NOON_COLOR = glm::vec3(0.90f, 0.86f, 0.76f);
        const glm::vec3 SUN_HORIZON_COLOR = glm::vec3(1.00f, 0.50f, 0.22f);
        const glm::vec3 MOON_COLOR = glm::vec3(0.55f, 0.65f, 0.95f);
        const float MOON_BRIGHTNESS = 0.12f;

        // Ambient light
        const glm::vec3 DAY_AMBIENT_SKY = glm::vec3(0.45f, 0.58f, 0.72f);
        const glm::vec3 DAY_AMBIENT_GROUND = glm::vec3(0.28f, 0.25f, 0.22f);
        const glm::vec3 NIGHT_AMBIENT_SKY = glm::vec3(0.05f, 0.065f, 0.13f);
        const glm::vec3 NIGHT_AMBIENT_GROUND = glm::vec3(0.02f, 0.022f, 0.04f);
        const glm::vec3 TWILIGHT_AMBIENT = glm::vec3(0.38f, 0.28f, 0.32f);

        // Sky gradient
        const glm::vec3 DAY_ZENITH = glm::vec3(0.25f, 0.50f, 0.90f);
        const glm::vec3 DAY_HORIZON = glm::vec3(0.62f, 0.80f, 0.95f);
        const glm::vec3 NIGHT_ZENITH = glm::vec3(0.004f, 0.008f, 0.035f);
        const glm::vec3 NIGHT_HORIZON = glm::vec3(0.03f, 0.045f, 0.10f);
        const glm::vec3 TWILIGHT_ZENITH = glm::vec3(0.20f, 0.25f, 0.50f);
        const glm::vec3 TWILIGHT_HORIZON = glm::vec3(0.95f, 0.50f, 0.30f);

        void updateState();
        float smoothstep(float edge0, float edge1, float x);

        float cycleSeconds;
        float hour;
        bool paused = false;

        LightState state;
};

#endif
