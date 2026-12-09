#ifndef __SKYSHADER_HPP__
#define __SKYSHADER_HPP__

#include "DayNightCycle.hpp"
#include "GLHeaders.hpp"
#include "Shader.hpp"

class SkyShader
{
    public:
        SkyShader();
        ~SkyShader();

        void draw(const LightState& light) const;

    private:
        Shader shader;
        GLuint vao = 0;
};

#endif
