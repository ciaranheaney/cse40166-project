#ifndef __ISLANDSCENE_HPP__
#define __ISLANDSCENE_HPP__

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "DayNightCycle.hpp"
#include "TerrainRenderer.hpp"
#include "GLHeaders.hpp"
#include "OceanShader.hpp"
#include "Props.hpp"
#include "Scene.hpp"
#include "SkyShader.hpp"
#include "Terrain.hpp"
#include "View.hpp"

class IslandScene : public Scene
{
    public:
        IslandScene();

        void handleKeyPress(SDL_Keycode key) override;
        void update(float deltaTime, const Input& input) override;
        void render() override;

        glm::mat4 getViewMatrix() const override;
        glm::vec4 getClearColor() const override;

        void resetView();
        void toggleViewMode();

    private:
        static constexpr int GRID_HALF_TILES = 200;
        static constexpr float TILE_SIZE = 1.0f;
        static constexpr float WORLD_SPAN = (GRID_HALF_TILES * 2 + 1) * TILE_SIZE;

        static constexpr int TERRAIN_RESOLUTION = 256;
        static constexpr int OCEAN_RESOLUTION = 2048;
        static constexpr unsigned int TERRAIN_SEED = 1337;

        static constexpr float DAY_LENGTH_SECONDS = 120.0f;
        static constexpr float START_HOUR = 9.0f;
        static constexpr float SKIP_HOURS = 3.0f;

        const glm::vec3 START_POSITION = glm::vec3(50.0f, 30.0f, 0.0f);
        const glm::vec3 RESET_POSITION = glm::vec3(0.0f, 10.0f, 10.0f);
        const glm::vec3 WALK_SPAWN_POSITION = glm::vec3(0.0f, 0.0f, 10.0f);

        static constexpr float START_PITCH = -45.0f;
        static constexpr float START_YAW = -90.0f;
        static constexpr float WALK_SPAWN_PITCH = -5.0f;
        static constexpr float WALK_EYE_HEIGHT = 3.0f;
        static constexpr float DEEP_WATER_HEIGHT = -1.0f;

        void placeProps();
        glm::vec3 getActiveViewPosition() const;

        Terrain terrain;
        Props props;

        DayNightCycle dayNight;
        SkyShader sky;
        TerrainRenderer terrainRenderer;
        OceanShader ocean;

        FlyView flyView;
        WalkView walkView;

        bool isWalking = true;
        float waveTime = 0.0f;
};

#endif
