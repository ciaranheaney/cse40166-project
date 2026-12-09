#include "SolarSystemShader.hpp"

SolarSystemShader::SolarSystemShader(const std::string& vertexFile, const std::string& fragmentFile)
    : Shader(vertexFile, fragmentFile)
{
}


void SolarSystemShader::setLightPosition(const glm::vec3& position) const
{
    setVec3("lightPosition", position);
}


void SolarSystemShader::setSun(bool sun) const
{
    setBool("isSun", sun);
}


void SolarSystemShader::drawBody(const Mesh& mesh, const GLuint texture, const glm::mat4& model) const
{
    bindTexture(0, texture);
    setInt("albedo", 0);

    draw(mesh, model);
}
