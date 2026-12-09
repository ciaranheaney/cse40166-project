#ifndef __SOLARSYSTEMSCENE_HPP__
#define __SOLARSYSTEMSCENE_HPP__

#include <glm/gtc/matrix_transform.hpp>
#include <vector>

#include "Mesh.hpp"
#include "Planet.hpp"
#include "Scene.hpp"
#include "SolarSystemShader.hpp"
#include "Texture.hpp"
#include "View.hpp"

class SolarSystemScene : public Scene
{
    public:
        SolarSystemScene();

        void handleKeyPress(SDL_Keycode key) override;
        void update(float deltaTime, const Input& input) override;
        void render() override;

        glm::mat4 getViewMatrix() const override;
        glm::vec4 getClearColor() const override;

        void togglePaused() { paused = !paused; }

        bool isEarthFocused() const;
        void focusEarth();

    private:
        void reset();
        void focusPlanet(int index);
        void focusWholeSystem();
        glm::vec3 getViewTarget() const;

        static constexpr float DEFAULT_YAW = 0.0f;
        static constexpr float DEFAULT_PITCH = 0.3f;
        static constexpr float DEFAULT_DISTANCE = 26.0f;
        static constexpr float PLANET_FOCUS_DISTANCE_SCALE = 6.0f;

        static constexpr float SUN_RADIUS = 1.5f;
        static constexpr float SUN_ROTATION_SPEED = 0.2f;

        static constexpr float URANUS_RING_SCALE = 0.85f;

        static constexpr int SUN_TEXTURE_INDEX = 0;
        static constexpr int EARTH_INDEX = 2;
        static constexpr int MOON_INDEX = 3;

        SolarSystemShader shader;

        Mesh sphereMesh;
        std::vector<Planet> planets;
        std::vector<GLuint> textures;
        
        Mesh saturnRingMesh;
        Mesh uranusRingMesh;
        GLuint saturnRingTexture;
        GLuint uranusRingTexture;

        OrbitView view;
        int focusedPlanet = -1;

        float sunRotation = 0.0f;
        bool paused = false;
};

#endif
