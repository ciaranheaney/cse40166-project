#include "SkyShader.hpp"

SkyShader::SkyShader()
    : shader("shaders/sky.vert", "shaders/sky.frag")
{
    glGenVertexArrays(1, &vao);
}


SkyShader::~SkyShader()
{
    if (vao != 0) glDeleteVertexArrays(1, &vao);
}


void SkyShader::draw(const LightState& light) const
{
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    glDisable(GL_BLEND);

    shader.bind();
    shader.setVec3("sunDirection", light.sunDirection);
    shader.setVec3("moonDirection", light.moonDirection);
    shader.setVec3("sunColor", light.sunColor);
    shader.setVec3("moonColor", light.moonColor);
    shader.setVec3("skyZenith", light.skyZenith);
    shader.setVec3("skyHorizon", light.skyHorizon);
    shader.setFloat("starVisibility", light.starVisibility);

    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);

    shader.unbind();

    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
}