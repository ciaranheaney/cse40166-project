#ifndef __MESH_HPP__
#define __MESH_HPP__

#include <glm/glm.hpp>
#include <string>
#include <vector>

#include "GLHeaders.hpp"

struct MeshVertex
{
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec3 tangent;
    glm::vec3 bitangent;
    glm::vec2 uv;
};

class Mesh
{
    public:
        explicit Mesh(const std::string& filepath);
        ~Mesh();

        void draw() const;
        bool isValid() const { return vao != 0; }

    private:
        bool loadFile(const std::string& filepath, std::vector<MeshVertex>& vertices) const;
        void addTangents(std::vector<MeshVertex>& vertices) const;
        void createBuffers(const std::vector<MeshVertex>& vertices);

        GLuint vao = 0;
        GLuint vbo = 0;
        GLsizei vertexCount = 0;
};

#endif