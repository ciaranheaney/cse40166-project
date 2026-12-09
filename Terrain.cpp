#include "Terrain.hpp"

Terrain::Terrain(int resolution, float worldSpan, unsigned int seed)
    : resolution(resolution), worldSpan(worldSpan), heights(resolution * resolution, 0.0f)
{
    generateHeights(seed);
    createHeightmapTexture();
    buildMesh();
}


Terrain::~Terrain()
{
    if (heightmapTex) glDeleteTextures(1, &heightmapTex);
}


void Terrain::generateHeights(unsigned int seed)
{
    float halfSpan = worldSpan * 0.5f;

    float p1 = std::fmod(seed * 0.173f, 6.28318f);
    float p2 = std::fmod(seed * 0.319f, 6.28318f);
    float p3 = std::fmod(seed * 0.541f, 6.28318f);

    const float outerRadius = 250.0f;
    const float maxDepth = 6.0f;
    const float peakHeight = 1.6f;

    for (int z = 0; z < resolution; ++z)
    {
        float v = static_cast<float>(z) / static_cast<float>(resolution - 1);
        float worldZ = -halfSpan + v * worldSpan;

        for (int x = 0; x < resolution; ++x)
        {
            float u = static_cast<float>(x) / static_cast<float>(resolution - 1);
            float worldX = -halfSpan + u * worldSpan;

            float dist = std::sqrt(worldX * worldX + worldZ * worldZ);
            float t = std::clamp(dist / outerRadius, 0.0f, 1.0f);
            t = std::pow(t, 0.5f);
            float smoothFalloff = 1.0f - (t * t * (3.0f - 2.0f * t));

            float dunes =
                std::sin(worldX * 0.09f + p1) * std::cos(worldZ * 0.09f + p2) * 0.22f +
                std::sin(worldX * 0.21f + p2) * std::sin(worldZ * 0.21f + p3) * 0.10f +
                std::cos((worldX - worldZ) * 0.42f + p3) * 0.04f;

            heights[z * resolution + x] = (maxDepth + peakHeight + dunes) * smoothFalloff - maxDepth;
        }
    }
}


void Terrain::createHeightmapTexture()
{
    glGenTextures(1, &heightmapTex);
    glBindTexture(GL_TEXTURE_2D, heightmapTex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R32F, resolution, resolution, 0, GL_RED, GL_FLOAT, heights.data());
    glBindTexture(GL_TEXTURE_2D, 0);
}


std::vector<StaticVertex> Terrain::buildVertexGrid() const
{
    float halfSpan = worldSpan * 0.5f;
    float cellSize = worldSpan / static_cast<float>(resolution - 1);

    std::vector<StaticVertex> grid(resolution * resolution);
    for (int z = 0; z < resolution; ++z)
    {
        for (int x = 0; x < resolution; ++x)
        {
            int idx = z * resolution + x;
            float hL = heights[z * resolution + std::max(x - 1, 0)];
            float hR = heights[z * resolution + std::min(x + 1, resolution - 1)];
            float hD = heights[std::max(z - 1, 0) * resolution + x];
            float hU = heights[std::min(z + 1, resolution - 1) * resolution + x];

            // A position and normal for every vertex of the height grid
            grid[idx].pos = glm::vec3(-halfSpan + x * cellSize, heights[idx], -halfSpan + z * cellSize);
            grid[idx].normal = glm::normalize(glm::vec3(hL - hR, 2.0f * cellSize, hD - hU));
        }
    }

    return grid;
}


void Terrain::buildMesh()
{
    std::vector<StaticVertex> grid = buildVertexGrid();

    std::vector<StaticVertex> vertices;
    vertices.reserve((resolution - 1) * (resolution - 1) * 6);

    for (int z = 0; z < resolution - 1; ++z)
    {
        for (int x = 0; x < resolution - 1; ++x)
        {
            const StaticVertex& tl = grid[z * resolution + x];
            const StaticVertex& tr = grid[z * resolution + (x + 1)];
            const StaticVertex& bl = grid[(z + 1) * resolution + x];
            const StaticVertex& br = grid[(z + 1) * resolution + (x + 1)];

            vertices.push_back(tl);
            vertices.push_back(bl);
            vertices.push_back(tr);

            vertices.push_back(tr);
            vertices.push_back(bl);
            vertices.push_back(br);
        }
    }

    mesh.upload(vertices);
}


void Terrain::setSandTexture(const std::string& texturePath)
{
    sandTexture = loadTexture(texturePath);
}

void Terrain::setSandNormalMap(const std::string& normalMapPath)
{
    sandNormalMap = loadTexture(normalMapPath);
}



void Terrain::bindTextures(GLuint heightmapUnit, GLuint sandUnit, GLuint sandNormalUnit) const
{
    glActiveTexture(GL_TEXTURE0 + heightmapUnit);
    glBindTexture(GL_TEXTURE_2D, heightmapTex);

    bindTexture(sandUnit, sandTexture);
    bindTexture(sandNormalUnit, sandNormalMap);
}


float Terrain::getHeightAt(float worldX, float worldZ) const
{
    float u = std::clamp((worldX / worldSpan) + 0.5f, 0.0f, 1.0f) * (resolution - 1);
    float v = std::clamp((worldZ / worldSpan) + 0.5f, 0.0f, 1.0f) * (resolution - 1);

    int x0 = static_cast<int>(u);
    int z0 = static_cast<int>(v);
    int x1 = std::min(x0 + 1, resolution - 1);
    int z1 = std::min(z0 + 1, resolution - 1);

    float fx = u - x0;
    float fz = v - z0;

    float h00 = heights[z0 * resolution + x0];
    float h10 = heights[z0 * resolution + x1];
    float h01 = heights[z1 * resolution + x0];
    float h11 = heights[z1 * resolution + x1];

    return glm::mix(glm::mix(h00, h10, fx), glm::mix(h01, h11, fx), fz);
}
