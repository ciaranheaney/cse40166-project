#ifndef __SCENE_HPP__
#define __SCENE_HPP__

#include <glm/glm.hpp>
#include <SDL3/SDL.h>

#include "Input.hpp"

class Scene
{
    public:
        virtual ~Scene() = default;
        
        virtual void handleKeyPress(SDL_Keycode key) = 0;
        virtual void update(float deltaTime, const Input& input) = 0;
        virtual void render() = 0;

        virtual glm::mat4 getViewMatrix() const = 0;
        virtual glm::vec4 getClearColor() const = 0;
};

#endif
