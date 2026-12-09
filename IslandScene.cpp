#include "IslandScene.hpp"

IslandScene::IslandScene()
    : terrain(TERRAIN_RESOLUTION, WORLD_SPAN, TERRAIN_SEED),
      props(terrain),
      dayNight(DAY_LENGTH_SECONDS, START_HOUR),
      terrainRenderer(terrain, props, WORLD_SPAN),
      ocean(OCEAN_RESOLUTION, WORLD_SPAN),
      flyView(START_POSITION, START_PITCH, START_YAW),
      walkView(terrain, WALK_SPAWN_POSITION, WALK_SPAWN_PITCH, START_YAW, WALK_EYE_HEIGHT)
{
    terrain.setSandTexture("textures/sand.bmp");
    terrain.setSandNormalMap("textures/sandNorm.bmp");
    placeProps();
}


void IslandScene::placeProps()
{
    size_t palmTree = props.addType("palmTree", {
        {"meshes/PalmTrunk.txt", "textures/palmTrunk.bmp", "textures/palmTrunkNorm.bmp"},
        {"meshes/PalmLeaves.txt", "textures/palmLeaves.bmp", "textures/palmLeavesNorm.bmp"}
    });

    size_t rock = props.addType("rock", {
        {"meshes/Rock.txt", "textures/rock.bmp", "textures/rockNorm.bmp"}
    });

    size_t log = props.addType("log", {
        {"meshes/Log.txt", "textures/driftWood.bmp", "textures/driftWoodNorm.bmp"}
    });

    // Palm trees
    props.place(palmTree, 0.0f,  0.0f, 0.11f, glm::vec3(0.0f, -45.0f, 10.0f));
    props.place(palmTree, 3.0f, -2.0f, 0.10f, glm::vec3(0.0f,  45.0f, 10.0f));
    props.place(palmTree, 0.0f, -3.0f, 0.09f, glm::vec3(0.0f, 195.0f, 10.0f));
    props.place(palmTree, -5.0f,  3.0f, 0.10f, glm::vec3(0.0f,  30.0f, 10.0f));
    props.place(palmTree,  6.0f, -5.0f, 0.11f, glm::vec3(0.0f, 120.0f, 10.0f));
    props.place(palmTree, -6.0f, -4.0f, 0.09f, glm::vec3(0.0f, 250.0f,  8.0f));
    props.place(palmTree,  3.0f,  7.0f, 0.10f, glm::vec3(0.0f,  75.0f, 12.0f));
    props.place(palmTree,  8.0f,  2.0f, 0.09f, glm::vec3(0.0f, 160.0f,  9.0f));
    props.place(palmTree,  0.0f, -10.0f, 0.10f, glm::vec3(0.0f, 310.0f, 10.0f));

    // Big rocks (middle of the island)
    props.place(rock, 4.0f,  2.0f, 0.1f, glm::vec3(0.0f,  0.0f, 0.0f));
    props.place(rock, 5.0f, -1.0f, 0.08f, glm::vec3(0.0f, 90.0f, 0.0f));
    props.place(rock, -8.0f,  2.0f, 0.09f, glm::vec3(0.0f,  40.0f, 0.0f));
    props.place(rock,  4.0f, -7.0f, 0.12f, glm::vec3(0.0f, 200.0f, 0.0f));
    props.place(rock, -1.0f,  9.0f, 0.08f, glm::vec3(0.0f, 130.0f, 0.0f));
    
    // Medium rocks
    props.place(rock,  7.0f,  7.0f, 0.06f, glm::vec3(0.0f, 300.0f, 0.0f));
    props.place(rock, -9.0f, -3.0f, 0.07f, glm::vec3(0.0f,  10.0f, 0.0f));

    // Small rocks
    props.place(rock,  -2.0f,  4.0f, 0.045f, glm::vec3(0.0f,  80.0f, 0.0f));
    props.place(rock, -3.0f, -5.0f, 0.05f,  glm::vec3(0.0f, 165.0f, 0.0f));
    props.place(rock,  6.0f,  2.0f, 0.04f,  glm::vec3(0.0f, 240.0f, 0.0f));
    props.place(rock, -6.0f,  0.0f, 0.05f,  glm::vec3(0.0f,  55.0f, 0.0f));
    props.place(rock,  2.0f, -5.0f, 0.04f,  glm::vec3(0.0f, 320.0f, 0.0f));
    props.place(rock, -2.0f,  7.0f, 0.045f, glm::vec3(0.0f,  25.0f, 0.0f));
    props.place(rock,  9.0f, -3.0f, 0.05f,  glm::vec3(0.0f, 110.0f, 0.0f));

    // Rocks near the shore
    props.place(rock, -14.0f,  6.0f, 0.08f, glm::vec3(0.0f, 190.0f, 0.0f));
    props.place(rock,  12.0f, -10.0f, 0.05f, glm::vec3(0.0f,  70.0f, 0.0f));
    props.place(rock,   3.0f,  15.0f, 0.07f, glm::vec3(0.0f, 280.0f, 0.0f));

    // Logs / driftwood
    props.place(log, 0.0f, 2.0f, 0.75f, glm::vec3(90.0f, 0.0f, 60.0f));
    props.place(log,  3.0f,  10.0f, 0.60f, glm::vec3(90.0f, 0.0f,  100.0f));
    props.place(log, -9.0f, -8.0f, 0.50f, glm::vec3(90.0f, 0.0f,  -30.0f));
    props.place(log, -13.0f,   7.0f, 0.40f, glm::vec3(90.0f, 0.0f,   70.0f));
    props.place(log,  11.0f, -10.0f, 0.25f, glm::vec3(90.0f, 0.0f,  -20.0f));
    props.place(log, -15.0f,  -6.0f, 0.20f, glm::vec3(90.0f, 0.0f,  130.0f));
    props.place(log,   4.0f,  15.0f, 0.25f, glm::vec3(90.0f, 0.0f,   10.0f));
    props.place(log,  14.0f,   3.0f, 0.35f, glm::vec3(90.0f, 0.0f,  160.0f));
    props.place(log,  -8.0f, -13.0f, 0.20f, glm::vec3(90.0f, 0.0f,  -75.0f));
}


void IslandScene::handleKeyPress(SDL_Keycode key)
{
    switch (key)
    {
        case SDLK_R:
            resetView();
            break;

        case SDLK_V:
            toggleViewMode();
            break;

        case SDLK_P:
            dayNight.togglePaused();
            break;

        case SDLK_T:
            dayNight.advanceHours(SKIP_HOURS);
            break;
    }
}


void IslandScene::update(float deltaTime, const Input& input)
{
    waveTime += deltaTime;
    dayNight.update(deltaTime);

    if (isWalking)
    {
        walkView.handleInput(input, deltaTime);
    }
    else
    {
        flyView.handleInput(input, deltaTime);
    }
}


void IslandScene::render()
{
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);

    int width = viewport[2];
    int height = viewport[3];

    if (width <= 0 || height <= 0)
    {
        return;
    }

    const LightState& light = dayNight.getState();
    glm::vec3 viewPosition = getActiveViewPosition();

    sky.draw(light);
    terrainRenderer.draw(light, viewPosition, width, height);
    ocean.draw(terrain, light, viewPosition, waveTime);
}


glm::vec3 IslandScene::getActiveViewPosition() const
{
    return isWalking ? walkView.getPosition() : flyView.getPosition();
}


glm::mat4 IslandScene::getViewMatrix() const
{
    return isWalking ? walkView.getViewMatrix() : flyView.getViewMatrix();
}


glm::vec4 IslandScene::getClearColor() const
{
    return dayNight.getClearColor();
}


void IslandScene::resetView()
{
    if (isWalking)
    {
        walkView.set(WALK_SPAWN_POSITION, WALK_SPAWN_PITCH, START_YAW);
    }
    else
    {
        flyView.set(RESET_POSITION, START_PITCH, START_YAW);
    }
}


void IslandScene::toggleViewMode()
{
    isWalking = !isWalking;

    if (isWalking)
    {
        glm::vec3 flyPosition = flyView.getPosition();

        if (terrain.getHeightAt(flyPosition.x, flyPosition.z) < DEEP_WATER_HEIGHT)
        {
            walkView.set(WALK_SPAWN_POSITION, WALK_SPAWN_PITCH, flyView.getYaw());
        }
        else
        {
            walkView.set(flyPosition, glm::clamp(flyView.getPitch(), -60.0f, 60.0f), flyView.getYaw());
        }
    }
    else
    {
        flyView.set(walkView.getPosition() + glm::vec3(0.0f, 1.0f, 0.0f), walkView.getPitch(), walkView.getYaw());
    }
}
