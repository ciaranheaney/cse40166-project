#ifndef __PROPS_HPP__
#define __PROPS_HPP__

#include <cstddef>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "Terrain.hpp"
#include "Mesh.hpp"
#include "Shader.hpp"
#include "Texture.hpp"

// The textures for one mesh
struct Material
{
    GLuint albedo = 0;
    GLuint normalMap = 0;
};

// Describes one mesh of a prop
struct PropPartSpec
{
    std::string meshFile;
    std::string albedoFile;
    std::string normalFile = "";
};

class Props
{
    public:
        Props(const Terrain& ground);
        size_t addType(const std::string propTypeName, const std::vector<PropPartSpec>& parts);
        void place(size_t type, float x, float z, float scale, const glm::vec3& rotationDegrees = glm::vec3(0.0f));
        void drawDepth(const Shader& shader) const;
        void drawLit(const Shader& shader, GLuint albedoUnit, GLuint normalUnit) const;

    private:
        struct PropPart
        {
            Mesh mesh;
            Material material;

            PropPart(const std::string& meshFile) : mesh(meshFile) {}
        };

        struct PropType
        {
            std::string name;
            std::vector<std::unique_ptr<PropPart>> propParts;
        };

        struct PropInstance
        {
            size_t propType;
            glm::mat4 model;
        };

        const Terrain& ground;
        std::vector<PropType> types;
        std::vector<PropInstance> instances;
};

#endif
