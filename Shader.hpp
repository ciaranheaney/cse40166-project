#ifndef __SHADER_HPP__
#define __SHADER_HPP__

#include <fstream>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <string>
#include <unordered_map>

#include "GLHeaders.hpp"
#include "Mesh.hpp"

class Shader
{
    public:
        Shader(const std::string& vertFilepath, const std::string& fragFilepath, GLuint matricesBindingPoint = MATRICES_BINDING_POINT);
        ~Shader();

        bool bind() const;
        void unbind() const;

        void draw(const Mesh& mesh, const glm::mat4& model) const;

        void setModel(const glm::mat4& model) const { setMat4("model", model); }

        void setInt(const std::string& name, int value) const;
        void setBool(const std::string& name, bool value) const;
        void setFloat(const std::string& name, float value) const;
        void setVec3(const std::string& name, const glm::vec3& value) const;
        void setMat4(const std::string& name, const glm::mat4& value) const;

        static constexpr GLuint MATRICES_BINDING_POINT = 0;

    protected:
        GLuint getProgram() const { return program; }

    private:
        static std::string readFile(const std::string& filepath);
        static GLuint compileShader(GLenum type, const std::string& source, const std::string& label);

        GLint getUniformLocation(const std::string& name) const;

        GLuint program = 0;
        mutable std::unordered_map<std::string, GLint> uniforms;
};

#endif
