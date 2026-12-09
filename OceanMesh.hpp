#ifndef __OCEANMESH_HPP__
#define __OCEANMESH_HPP__

#include "StaticMesh.hpp"

class OceanMesh
{
public:
    OceanMesh(int resolution, float worldSpan);

    void draw() const { mesh.draw(); }
    float getWorldSpan() const { return worldSpan; }

private:
    void buildMesh();

    int resolution;
    float worldSpan;

    StaticMesh mesh;
};

#endif
