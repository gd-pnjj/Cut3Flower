/**
 * @file gl_loader.cpp
 * @brief Loads OpenGL entry points and logs context information.
 */
#include "gl_loader.h"
#include "logger.h"
#include <GLFW/glfw3.h>

namespace gl {

void initialize() {
    FLOG_TRACE("Loading OpenGL functions via glfwGetProcAddress");
    load();
    
    FLOG_INFO("OpenGL version: {}", reinterpret_cast<const char*>(glGetString(GL_VERSION)));
    FLOG_INFO("Renderer: {}", reinterpret_cast<const char*>(glGetString(GL_RENDERER)));
    FLOG_INFO("Vendor: {}", reinterpret_cast<const char*>(glGetString(GL_VENDOR)));
    FLOG_INFO("GLSL version: {}", reinterpret_cast<const char*>(glGetString(GL_SHADING_LANGUAGE_VERSION)));
}

} // namespace gl