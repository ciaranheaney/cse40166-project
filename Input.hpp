#ifndef __INPUT_HPP__
#define __INPUT_HPP__

#include <SDL3/SDL.h>
#include <vector>

class Input
{
    public:
        void pollEvents();
        const std::vector<SDL_Keycode>& getPressedKeys() const { return pressedKeys; }
        bool quitRequested() const { return quit; }
        bool isKeyDown(SDL_Scancode scancode) const;

    private:
        bool quit = false;
        std::vector<SDL_Keycode> pressedKeys;
        const bool* keyState = nullptr;
};

#endif
