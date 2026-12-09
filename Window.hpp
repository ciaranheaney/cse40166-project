#ifndef __WINDOW_HPP__
#define __WINDOW_HPP__

#include <iostream>
#include <SDL3/SDL.h>
#include <string>

#include "GLHeaders.hpp"

class Window
{
    public:
        Window(const std::string& title, int width, int height);
        ~Window();

        int initialize();
        void swapBuffers() const;

        int getWidth() const { return width; }
        int getHeight() const { return height; }

    private:
        std::string title;
        int width;
        int height;

        SDL_Window* window = NULL;
        SDL_GLContext context = NULL;
};

#endif
