#include "Mesh.hpp"

#include <cstddef>
#include <fstream>
#include <iostream>


Mesh::Mesh(const std::string& filepath)
{
    std::vector<MeshVertex> vertices;

    if (!loadFile(filepath, vertices))
    {
        return;
    }

    addTangents(vertices);
    createBuffers(vertices);
}


Mesh::~Mesh()
{
    if (vbo != 0) glDeleteBuffers(1, &vbo);
    if (vao != 0) glDeleteVertexArrays(1, &vao);
}


bool Mesh::loadFile(const std::string& filepath, std::vector<MeshVertex>& vertices) const
{
    std::ifstream file(filepath);
    if (!file.is_open())
    {
        std::cerr << "Failed to open mesh file: " << filepath << '\n';
        return false;
    }

    int count = 0;
    file >> count;

    if (count <= 0)
    {
        std::cerr << "Mesh file has a bad vertex count (" << count << "): " << filepath << '\n';
        return false;
    }

    vertices.resize(count);

    for (MeshVertex& v : vertices) file >> v.position.x >> v.position.y >> v.position.z;
    for (MeshVertex& v : vertices) file >> v.normal.x >> v.normal.y >> v.normal.z;
    for (MeshVertex& v : vertices) file >> v.uv.x >> v.uv.y;

    return true;
}


void Mesh::addTangents(std::vector<MeshVertex>& vertices) const
{
    for (size_t i = 0; i + 2 < vertices.size(); i += 3)
    {
        MeshVertex& a = vertices[i];
        MeshVertex& b = vertices[i + 1];
        MeshVertex& c = vertices[i + 2];

        glm::vec3 ab = b.position - a.position, ac = c.position - a.position;
        glm::vec2 uAB = b.uv - a.uv, uAC = c.uv - a.uv;

        float det = uAB.x * uAC.y - uAC.x * uAB.y;
        float invD = (det != 0.0f) ? 1.0f / det : 1.0f;

        glm::vec3 tangent = invD * (uAC.y * ab - uAB.y * ac);
        glm::vec3 bitangent = invD * (-uAC.x * ab + uAB.x * ac);

        a.tangent = b.tangent = c.tangent = tangent;
        a.bitangent = b.bitangent = c.bitangent = bitangent;
    }
}


void Mesh::createBuffers(const std::vector<MeshVertex>& vertices)
{
    vertexCount = static_cast<GLsizei>(vertices.size());

    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(MeshVertex), vertices.data(), GL_STATIC_DRAW);

    // Position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex), (void*)offsetof(MeshVertex, position));
    glEnableVertexAttribArray(0);

    // Normal vector attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex), (void*)offsetof(MeshVertex, normal));
    glEnableVertexAttribArray(1);

    // Tangent attribute
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex), (void*)offsetof(MeshVertex, tangent));
    glEnableVertexAttribArray(2);

    // Bitangent attribute
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(MeshVertex), (void*)offsetof(MeshVertex, bitangent));
    glEnableVertexAttribArray(3);

    // UV coordinate attribute
    glVertexAttribPointer(4, 2, GL_FLOAT, GL_FALSE, sizeof(MeshVertex), (void*)offsetof(MeshVertex, uv));
    glEnableVertexAttribArray(4);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}


void Mesh::draw() const
{
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, vertexCount);
    glBindVertexArray(0);
}