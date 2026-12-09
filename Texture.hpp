#ifndef __TEXTURE_HPP__
#define __TEXTURE_HPP__

#include <iostream>
#include <SDL3/SDL.h>
#include <string>

#include "GLHeaders.hpp"

GLuint makeColorTexture(unsigned char r, unsigned char g, unsigned char b);
GLuint loadTexture(const std::string& path, bool repeat = true);
void bindTexture(GLuint unit, GLuint texture);

#endif