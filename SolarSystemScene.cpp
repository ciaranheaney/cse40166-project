#include "SolarSystemScene.hpp"

SolarSystemScene::SolarSystemScene()
    : shader("shaders/solar.vert", "shaders/solar.frag"),
      sphereMesh("meshes/Planet.txt"),
      saturnRingMesh("meshes/SaturnRing.txt"),
      uranusRingMesh("meshes/UranusRing.txt"),
      saturnRingTexture(loadTexture("textures/saturnRing.bmp")),
      uranusRingTexture(loadTexture("textures/uranusRing.bmp")),
      view(DEFAULT_YAW, DEFAULT_PITCH, DEFAULT_DISTANCE)
{

    const std::vector<std::string> textureFiles = {
        "textures/sun.bmp",
        "textures/mercury.bmp",
        "textures/venus.bmp",
        "textures/earth.bmp",
        "textures/moon.bmp",
        "textures/mars.bmp",
        "textures/jupiter.bmp",
        "textures/saturn.bmp",
        "textures/uranus.bmp",
        "textures/neptune.bmp"
    };

    textures.reserve(textureFiles.size());
    for (const std::string& file : textureFiles)
    {
        textures.push_back(loadTexture(file));
    }

    planets = {
        // Name, texture index, radius, orbitRadius, orbitSpeed, rotationSpeed, axialTilt
        {"Mercury",          1,  0.08f,        2.8f,      0.80f,          1.5f,     0.03f},
        {"Venus",            2,  0.19f,        4.4f,      0.45f,          0.7f,     0.05f},
        {"Earth",            3,  0.20f,        5.8f,      0.30f,          2.0f,     0.41f},
        {"Moon",             4, 0.055f,        0.6f,      1.20f,          0.0f,     0.03f},
        {"Mars",             5,  0.11f,        8.3f,      0.24f,          1.2f,     0.44f},
        {"Jupiter",          6,  0.75f,       25.0f,      0.13f,          2.0f,     0.05f},
        {"Saturn",           7,  0.63f,       45.0f,      0.09f,          1.5f,     0.47f},
        {"Uranus",           8,  0.40f,       62.0f,     0.065f,          1.0f,     1.71f},
        {"Neptune",          9,  0.38f,       78.0f,      0.05f,          1.1f,     0.49f}
    };

    planets[MOON_INDEX].setParent(&planets[EARTH_INDEX]);
}


void SolarSystemScene::handleKeyPress(SDL_Keycode key)
{
    switch (key)
    {
        case SDLK_R:
            reset();
            break;

        case SDLK_SPACE:
            togglePaused();
            break;

        case SDLK_0:
            focusWholeSystem();
            break;

        case SDLK_1:
        case SDLK_2:
        case SDLK_3:
        case SDLK_4:
        case SDLK_5:
        case SDLK_6:
        case SDLK_7:
        case SDLK_8:
        case SDLK_9:
            focusPlanet(static_cast<int>(key) - static_cast<int>(SDLK_1));
            break;
    }
}


void SolarSystemScene::update(float deltaTime, const Input& input)
{
    view.handleInput(input, deltaTime);

    if (!paused)
    {
        sunRotation += deltaTime * SUN_ROTATION_SPEED;

        for (Planet& planet : planets)
        {
            planet.update(deltaTime);
        }
    }
}


void SolarSystemScene::render()
{
    shader.bind();
    shader.setLightPosition(glm::vec3(0.0f));

    // The sun emits light instead of receiving it
    shader.setSun(true);
    glm::mat4 sunModel = glm::rotate(glm::mat4(1.0f), sunRotation, glm::vec3(0.0f, 1.0f, 0.0f));
    sunModel = glm::scale(sunModel, glm::vec3(SUN_RADIUS));
    shader.drawBody(sphereMesh, textures[SUN_TEXTURE_INDEX], sunModel);
    shader.setSun(false);

    for (const Planet& planet : planets)
    {
        glm::mat4 model = planet.getModel();
        shader.drawBody(sphereMesh, textures[planet.getMeshIndex()], model);

        if (planet.getName() == "Saturn")
        {
            shader.drawBody(saturnRingMesh, saturnRingTexture, model);
        }
        else if (planet.getName() == "Uranus")
        {
            shader.drawBody(uranusRingMesh, uranusRingTexture, model);
        }
    }

    shader.unbind();
}


glm::mat4 SolarSystemScene::getViewMatrix() const
{
    return view.getViewMatrix(getViewTarget());
}


glm::vec4 SolarSystemScene::getClearColor() const
{
    return glm::vec4(0.005f, 0.005f, 0.015f, 1.0f);
}


bool SolarSystemScene::isEarthFocused() const
{
    return focusedPlanet >= 0 && planets[focusedPlanet].getName() == "Earth";
}


void SolarSystemScene::focusEarth()
{
    focusedPlanet = EARTH_INDEX;
    view.set(DEFAULT_YAW, DEFAULT_PITCH, planets[focusedPlanet].getRadius() * PLANET_FOCUS_DISTANCE_SCALE);
}


void SolarSystemScene::reset()
{
    view.set(DEFAULT_YAW, DEFAULT_PITCH, DEFAULT_DISTANCE);

    focusedPlanet = -1;
    paused = false;
    sunRotation = 0.0f;

    for (Planet& planet : planets)
    {
        planet.reset();
    }
}


void SolarSystemScene::focusPlanet(int index)
{
    focusedPlanet = index;
    view.setDistance(planets[index].getRadius() * PLANET_FOCUS_DISTANCE_SCALE);
}


void SolarSystemScene::focusWholeSystem()
{
    focusedPlanet = -1;
    view.setDistance(DEFAULT_DISTANCE);
}


glm::vec3 SolarSystemScene::getViewTarget() const
{
    if (focusedPlanet >= 0)
    {
        return planets[focusedPlanet].getPosition();
    }

    return glm::vec3(0.0f);
}
