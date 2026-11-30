#include "core/engine.h"

#include <cstdlib>
#include <iostream>

#include "core/managers/texture_manager.h"
#include "utils/gl_utils.h"


WindowObject* Engine::window = nullptr;


WindowObject* Engine::Init(const WindowProperties & props)
{
#ifdef __linux__
    // GLEW (GLX) and glfwSetWindowPos require X11/XWayland on Linux.
    // The bundled GLFW header predates GLFW_PLATFORM_X11, so provide fallback values for GLFW 3.4+.
#   ifndef GLFW_PLATFORM
#       define GLFW_PLATFORM 0x00050003
#   endif
#   ifndef GLFW_PLATFORM_X11
#       define GLFW_PLATFORM_X11 0x00060004
#   endif
    if (std::getenv("DISPLAY")) {
        glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
    }
#endif

    /* Initialize the library */
    if (!glfwInit())
        exit(0);

    window = new WindowObject(props);

    glewExperimental = true;
    GLenum err = glewInit();
    if (GLEW_OK != err)
    {
        // Serious problem
        fprintf(stderr, "Error: %s\n", glewGetErrorString(err));
        exit(0);
    }

    TextureManager::Init(window->props.selfDir);

    return window;
}


WindowObject* Engine::GetWindow()
{
    return window;
}


void Engine::Exit()
{
    std::cout << "=====================================================" << std::endl;
    std::cout << "Engine closed. Exit" << std::endl;
    glfwTerminate();
}


double Engine::GetElapsedTime()
{
    return glfwGetTime();
}
