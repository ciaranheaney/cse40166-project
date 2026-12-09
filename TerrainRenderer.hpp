#ifndef __TERRAINRENDERER_HPP__
#define __TERRAINRENDERER_HPP__

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>

#include "DayNightCycle.hpp"
#include "Framebuffer.hpp"
#include "GLHeaders.hpp"
#include "Terrain.hpp"
#include "Props.hpp"
#include "Shader.hpp"
#include "Texture.hpp"

class TerrainRenderer
{
    public:
        TerrainRenderer(const Terrain& terrain, const Props& props, float worldSpan);
        ~TerrainRenderer();

        void draw(const LightState& light, const glm::vec3& viewPosition, int width, int height);

    private:
        static constexpr int SHADOW_MAP_SIZE = 8192;
        static constexpr float SHADOW_EXTENT = 100.0f;
        static constexpr float SHADOW_DISTANCE = 300.0f;

        enum GeometryUnit { HEIGHTMAP = 0, SAND = 1, PROP_ALBEDO = 2, PROP_NORMAL = 3, SAND_NORMAL = 4 };
        enum LightingUnit { G_ALBEDO = 0, G_NORMAL = 1, G_POSITION = 2, SHADOW = 3 };

        glm::mat4 getLightViewProjection(const glm::vec3& lightDirection) const;

        void resizeGBuffer(int width, int height);

        void renderShadowPass(const glm::mat4& lightViewProjection);
        void renderGeometryPass();
        void renderLightingPass(const LightState& light, const glm::mat4& lightViewProjection, const glm::vec3& viewPosition, int width, int height);

        float worldSpan;
        const Terrain& terrain;
        const Props& props;

        Shader shadowShader;
        Shader geometryShader;
        Shader lightingShader;

        std::unique_ptr<Framebuffer> gBuffer;
        std::unique_ptr<Framebuffer> shadowBuffer;

        GLuint fallbackTexture;
        GLuint fullscreenVAO = 0;
};

#endif
