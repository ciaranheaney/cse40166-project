#ifndef __STATICMESH_HPP__
#define __STATICMESH_HPP__

#include <cstddef>
#include <glm/glm.hpp>
#include <vector>

#include "GLHeaders.hpp"

struct StaticVertex
{
    glm::vec3 pos;
    glm::vec3 normal;
};

class StaticMesh
{
    public:
        StaticMesh() = default;
        ~StaticMesh();

        void upload(const std::vector<StaticVertex>& vertices);
        void draw() const;

    private:
        GLuint vao = 0;
        GLuint vbo = 0;
        GLsizei vertexCount = 0;
};

#endif
