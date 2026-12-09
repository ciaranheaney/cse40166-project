#include "TerrainRenderer.hpp"

TerrainRenderer::TerrainRenderer(const Terrain& terrain, const Props& props, float span)
    : worldSpan(span),
      shadowShader("shaders/shadow.vert", "shaders/shadow.frag"),
      geometryShader("shaders/geom.vert", "shaders/geom.frag"),
      lightingShader("shaders/light.vert", "shaders/light.frag"),
      fallbackTexture(makeColorTexture(255, 255, 255)),
      terrain(terrain),
      props(props)
{
    glGenVertexArrays(1, &fullscreenVAO);

    shadowBuffer = std::make_unique<Framebuffer>(1, SHADOW_MAP_SIZE, SHADOW_MAP_SIZE, true);

    glBindTexture(GL_TEXTURE_2D, shadowBuffer->getTexture(0));
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
}


TerrainRenderer::~TerrainRenderer()
{
    if (fullscreenVAO != 0) glDeleteVertexArrays(1, &fullscreenVAO);
}


void TerrainRenderer::draw(const LightState& light, const glm::vec3& viewPosition, int width, int height)
{
    resizeGBuffer(width, height);

    glm::mat4 lightViewProjection = getLightViewProjection(light.lightDirection);

    renderShadowPass(lightViewProjection);
    renderGeometryPass();
    renderLightingPass(light, lightViewProjection, viewPosition, width, height);

    gBuffer->blitDepthToDefault();
}


glm::mat4 TerrainRenderer::getLightViewProjection(const glm::vec3& lightDirection) const
{
    glm::vec3 lightPosition = glm::normalize(lightDirection) * SHADOW_DISTANCE;

    glm::mat4 view = glm::lookAt(lightPosition, glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    glm::mat4 projection = glm::ortho(-SHADOW_EXTENT, SHADOW_EXTENT, -SHADOW_EXTENT, SHADOW_EXTENT, 1.0f, SHADOW_DISTANCE + 150.0f);

    return projection * view;
}


void TerrainRenderer::resizeGBuffer(int width, int height)
{
    if (!gBuffer || gBuffer->getWidth() != width || gBuffer->getHeight() != height)
    {
        gBuffer = std::make_unique<Framebuffer>(3, width, height, true);
    }
}


void TerrainRenderer::renderShadowPass(const glm::mat4& lightViewProjection)
{
    shadowBuffer->bind(1);

    glViewport(0, 0, SHADOW_MAP_SIZE, SHADOW_MAP_SIZE);

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    const GLfloat farDepth[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    glClearBufferfv(GL_COLOR, 0, farDepth);
    glClear(GL_DEPTH_BUFFER_BIT);

    shadowShader.bind();
    shadowShader.setMat4("lightViewProjection", lightViewProjection);
    shadowShader.setModel(glm::mat4(1.0f));
    terrain.draw();

    props.drawDepth(shadowShader);

    shadowShader.unbind();
    shadowBuffer->unbind();
}


void TerrainRenderer::renderGeometryPass()
{
    gBuffer->bind(3);
    glViewport(0, 0, gBuffer->getWidth(), gBuffer->getHeight());

    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);

    gBuffer->clear();

    geometryShader.bind();

    geometryShader.setFloat("worldSpan", worldSpan);
    geometryShader.setInt("heightmap", HEIGHTMAP);
    geometryShader.setInt("sandTexture", SAND);
    geometryShader.setInt("sandNormalMap", SAND_NORMAL);
    geometryShader.setInt("propAlbedo", PROP_ALBEDO);
    geometryShader.setInt("propNormalMap", PROP_NORMAL);

    // Terrain
    bindTexture(PROP_ALBEDO, fallbackTexture);
    bindTexture(PROP_NORMAL, fallbackTexture);
    terrain.bindTextures(HEIGHTMAP, SAND, SAND_NORMAL);
    geometryShader.setBool("isTerrain", true);
    geometryShader.setModel(glm::mat4(1.0f));
    terrain.draw();

    // Props
    geometryShader.setBool("isTerrain", false);
    props.drawLit(geometryShader, PROP_ALBEDO, PROP_NORMAL);

    GLenum error = glGetError();
    if (error != GL_NO_ERROR) std::cerr << "GL error after geometry pass: 0x" << std::hex << error << std::dec << '\n';

    geometryShader.unbind();
    gBuffer->unbind();
}


void TerrainRenderer::renderLightingPass(const LightState& light, const glm::mat4& lightViewProjection, const glm::vec3& viewPosition, int width, int height)
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glViewport(0, 0, width, height);

    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    glDisable(GL_BLEND);

    lightingShader.bind();

    lightingShader.setInt("gAlbedo", G_ALBEDO);
    lightingShader.setInt("gNormal", G_NORMAL);
    lightingShader.setInt("gPosition", G_POSITION);
    lightingShader.setInt("shadowMap", SHADOW);

    lightingShader.setMat4("lightViewProjection", lightViewProjection);
    lightingShader.setFloat("shadowMapSize", static_cast<float>(SHADOW_MAP_SIZE));

    lightingShader.setVec3("lightDirection", glm::normalize(light.lightDirection));
    lightingShader.setVec3("lightColor", light.lightColor);
    lightingShader.setVec3("ambientSky", light.ambientSky);
    lightingShader.setVec3("ambientGround", light.ambientGround);
    lightingShader.setVec3("viewPosition", viewPosition);

    glActiveTexture(GL_TEXTURE0 + G_ALBEDO);
    glBindTexture(GL_TEXTURE_2D, gBuffer->getTexture(Framebuffer::ALBEDO));

    glActiveTexture(GL_TEXTURE0 + G_NORMAL);
    glBindTexture(GL_TEXTURE_2D, gBuffer->getTexture(Framebuffer::NORMAL));

    glActiveTexture(GL_TEXTURE0 + G_POSITION);
    glBindTexture(GL_TEXTURE_2D, gBuffer->getTexture(Framebuffer::POSITION));

    glActiveTexture(GL_TEXTURE0 + SHADOW);
    glBindTexture(GL_TEXTURE_2D, shadowBuffer->getTexture(0));

    glBindVertexArray(fullscreenVAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glBindVertexArray(0);

    lightingShader.unbind();

    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
}
