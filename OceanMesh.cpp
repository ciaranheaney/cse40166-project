#include "OceanMesh.hpp"

OceanMesh::OceanMesh(int resolution, float worldSpan)
    : resolution(resolution), 
      worldSpan(worldSpan)
{
    buildMesh();
}

void OceanMesh::buildMesh()
{
    float halfSpan = worldSpan * 0.5f;
    float cellSize = worldSpan / static_cast<float>(resolution - 1);
    glm::vec3 up(0.0f, 1.0f, 0.0f);

    std::vector<StaticVertex> vertices;
    vertices.reserve((resolution - 1) * (resolution - 1) * 6);

    for (int z = 0; z < resolution - 1; ++z)
    {
        for (int x = 0; x < resolution - 1; ++x)
        {
            float x0 = -halfSpan + x * cellSize;
            float x1 = x0 + cellSize;
            float z0 = -halfSpan + z * cellSize;
            float z1 = z0 + cellSize;

            StaticVertex tl{{x0, 0.0f, z0}, up};
            StaticVertex tr{{x1, 0.0f, z0}, up};
            StaticVertex bl{{x0, 0.0f, z1}, up};
            StaticVertex br{{x1, 0.0f, z1}, up};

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
