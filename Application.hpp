#ifndef __APPLICATION_HPP__
#define __APPLICATION_HPP__

#include <chrono>
#include <SDL3/SDL.h>

#include "Input.hpp"
#include "IslandScene.hpp"
#include "Scene.hpp"
#include "SolarSystemScene.hpp"
#include "Window.hpp"
#include "UBO.hpp"

enum SceneMode { SOLAR_SYSTEM, ISLAND };

class Application
{
    public:
        explicit Application(Window& window);

        void run();

    private:
        void handleKeyPress(SDL_Keycode key);
        void switchScene();
        Scene& getCurrentScene();

        void setView(const glm::mat4& view);
        void beginFrame(const glm::vec4& clearColor) const;

        Window& window;
        Input input;

        enum UBOSlot { VIEW = 0, PROJECTION = 1 };
        UBO<glm::mat4, 2> ubo{};

        SolarSystemScene solarScene;
        IslandScene islandScene;

        SceneMode currentScene = SceneMode::SOLAR_SYSTEM;
        bool running = true;
};

#endif
