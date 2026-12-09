#ifndef __OCEANSHADER_HPP__
#define __OCEANSHADER_HPP__

#include <glm/glm.hpp>

#include "DayNightCycle.hpp"
#include "Terrain.hpp"
#include "OceanMesh.hpp"
#include "Shader.hpp"

class OceanShader
{
    public:
        OceanShader(int resolution, float worldSpan);

        void draw(const Terrain& terrain, const LightState& light, const glm::vec3& viewPosition, float time);

    private:
        enum Unit { HEIGHTMAP = 0, SAND = 1, SAND_NORMAL = 2 };
        
        static constexpr float FOG_START = 175.0f;
        static constexpr float FOG_END = 200.0f;

        float worldSpan;

        Shader shader;
        OceanMesh oceanMesh;
};

#endif
