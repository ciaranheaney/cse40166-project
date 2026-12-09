#include "Application.hpp"
#include "Window.hpp"

constexpr int RESX = 1400;
constexpr int RESY = 840;

int main(int argc, char** argv)
{
    Window window("Solar System Explorer", RESX, RESY);

    int status = window.initialize();
    if (status != 0)
    {
        return status;
    }

    Application app(window);
    app.run();

    return 0;
}
