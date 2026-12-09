#include "OceanShader.hpp"

OceanShader::OceanShader(int resolution, float span)
    : worldSpan(span),
      shader("shaders/water.vert", "shaders/water.frag"),
      oceanMesh(resolution, span)
{
}


void OceanShader::draw(const Terrain& terrain, const LightState& light, const glm::vec3& viewPosition, float time)
{
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    shader.bind();

    terrain.bindTextures(HEIGHTMAP, SAND, SAND_NORMAL);
    shader.setInt("heightmap", HEIGHTMAP);
    shader.setFloat("worldSpan", worldSpan);

    shader.setFloat("time", time);
    shader.setVec3("viewPosition", viewPosition);

    shader.setVec3("lightDirection", glm::normalize(light.lightDirection));
    shader.setVec3("lightColor", light.lightColor);
    shader.setVec3("ambientSky", light.ambientSky);
    shader.setVec3("ambientGround", light.ambientGround);
    shader.setVec3("skyReflection", light.skyHorizon);

    shader.setFloat("fogStart", FOG_START);
    shader.setFloat("fogEnd", FOG_END);
    shader.setVec3("fogColor", light.skyHorizon);

    oceanMesh.draw();

    shader.unbind();

    glDepthMask(GL_TRUE);
}
