#include "Input.hpp"

void Input::pollEvents()
{
    pressedKeys.clear();

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_EVENT_QUIT)
        {
            quit = true;
        }

        if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat)
        {
            pressedKeys.push_back(event.key.key);
        }
    }

    keyState = SDL_GetKeyboardState(NULL);
}


bool Input::isKeyDown(SDL_Scancode scancode) const
{
    return keyState != nullptr && keyState[scancode];
}
