#ifndef __SOLARSYSTEMSHADER_HPP__
#define __SOLARSYSTEMSHADER_HPP__

#include <glm/glm.hpp>
#include <string>

#include "Mesh.hpp"
#include "Shader.hpp"
#include "Texture.hpp"

class SolarSystemShader : public Shader
{
    public:
        SolarSystemShader(const std::string& vertexFile, const std::string& fragmentFile);

        void drawBody(const Mesh& mesh, const GLuint texture, const glm::mat4& model) const;
        void setLightPosition(const glm::vec3& position) const;
        void setSun(bool sun) const;
};

#endif
