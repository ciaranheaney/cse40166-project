#include "Application.hpp"

Application::Application(Window& windowRef)
    : window(windowRef)
{
    int width = windowRef.getWidth();
    int height = windowRef.getHeight();

    glViewport(0, 0, width, height);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glm::mat4 projection = glm::perspective(glm::radians(45.0f), static_cast<float>(width) / height, 0.001f, 10000.0f);
    ubo.set(PROJECTION, projection);
}


void Application::run()
{
    std::chrono::time_point<std::chrono::steady_clock> lastTime = std::chrono::steady_clock::now();

    while (running)
    {
        input.pollEvents();

        if (input.quitRequested())
        {
            running = false;
        }

        for (SDL_Keycode key : input.getPressedKeys())
        {
            handleKeyPress(key);
        }

        std::chrono::time_point<std::chrono::steady_clock> currentTime = std::chrono::steady_clock::now();
        float deltaTime = std::chrono::duration<float>(currentTime - lastTime).count();
        lastTime = currentTime;

        Scene& scene = getCurrentScene();
        scene.update(deltaTime, input);

        setView(scene.getViewMatrix());
        beginFrame(scene.getClearColor());
        scene.render();

        window.swapBuffers();
    }
}


void Application::handleKeyPress(SDL_Keycode key)
{
    switch (key)
    {
        case SDLK_Q:
            running = false;
            break;

        case SDLK_RETURN:
            switchScene();
            break;

        default:
            getCurrentScene().handleKeyPress(key);
            break;
    }
}


void Application::switchScene()
{
    if (currentScene == SceneMode::SOLAR_SYSTEM)
    {
        if (solarScene.isEarthFocused())
        {
            currentScene = SceneMode::ISLAND;
            islandScene.resetView();
        }
    }
    else
    {
        currentScene = SceneMode::SOLAR_SYSTEM;
        solarScene.focusEarth();
    }
}


Scene& Application::getCurrentScene()
{
    if (currentScene == SceneMode::SOLAR_SYSTEM)
    {
        return solarScene;
    }

    return islandScene;
}


void Application::setView(const glm::mat4& view)
{
    ubo.set(VIEW, view);
}


void Application::beginFrame(const glm::vec4& clearColor) const
{
    glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}