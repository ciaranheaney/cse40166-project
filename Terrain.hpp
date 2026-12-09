#ifndef __TERRAIN_HPP__
#define __TERRAIN_HPP__

#include <algorithm>
#include <cmath>
#include <glm/glm.hpp>
#include <string>
#include <vector>

#include "GLHeaders.hpp"
#include "StaticMesh.hpp"
#include "Texture.hpp"

class Terrain
{
    public:
        Terrain(int resolution, float worldSpan, unsigned int seed = 1337);
        ~Terrain();

        void setSandTexture(const std::string& texturePath);
        void setSandNormalMap(const std::string& normalMapPath);
        void bindTextures(GLuint heightmapUnit, GLuint sandUnit, GLuint sandNormalUnit) const;
        void draw() const { mesh.draw(); }

        float getHeightAt(float worldX, float worldZ) const;
        float getWorldSpan() const { return worldSpan; }

    private:
        void generateHeights(unsigned int seed);
        void createHeightmapTexture();

        std::vector<StaticVertex> buildVertexGrid() const;
        void buildMesh();

        int resolution;
        float worldSpan;
        std::vector<float> heights;

        StaticMesh mesh;

        GLuint heightmapTex = 0;
        GLuint sandTexture;
        GLuint sandNormalMap = 0;
};

#endif
