#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "scene/World.h"

namespace {
glm::vec2 mouseMove(0.0f);
float wheel = 0.0f;

void mouse_callback(GLFWwindow*, double x, double y)
{
    static bool first = true;
    static glm::vec2 last;
    glm::vec2 now((float)x, (float)y);
    if (!first) mouseMove += now - last;
    last = now;
    first = false;
}
void scroll_callback(GLFWwindow*, double, double y) { wheel += (float)y; }
void framebuffer_size_callback(GLFWwindow*, int width, int height) { glViewport(0, 0, width, height); }

Input processInput(GLFWwindow* w)
{
    static bool before[GLFW_KEY_LAST + 1] = {};
    auto down = [w](int key) { return glfwGetKey(w, key) == GLFW_PRESS; };
    auto pressed = [&](int key) {                 // only the first frame of a press
        bool now = down(key), result = now && !before[key];
        before[key] = now;
        return result;
    };
    Input in;
    in.forward = down(GLFW_KEY_W); in.back = down(GLFW_KEY_S);
    in.left = down(GLFW_KEY_A);    in.right = down(GLFW_KEY_D);
    in.up = down(GLFW_KEY_SPACE);  in.down = down(GLFW_KEY_LEFT_CONTROL);
    in.fast = down(GLFW_KEY_LEFT_SHIFT);
    in.interact = pressed(GLFW_KEY_E);
    in.lamp = pressed(GLFW_KEY_L);
    in.curtain = pressed(GLFW_KEY_C);
    in.launch = pressed(GLFW_KEY_F);
    for (int i = 1; i <= 3; i++)
        if (pressed(GLFW_KEY_0 + i)) in.cameraMode = i;
    in.look = mouseMove; mouseMove = glm::vec2(0.0f);
    in.scroll = wheel;   wheel = 0.0f;
    return in;
}
}

int main()
{
    if (!glfwInit()) return 1;
    GLFWwindow* window = glfwCreateWindow(1280, 720, "Underwater City", nullptr, nullptr);
    if (!window) { glfwTerminate(); return 1; }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return 1;

    std::cout << "1 free roam | 2 orbit (mouse, wheel) | 3 driver seat\n"
                 "WASD move | Space up | Ctrl down | Shift fast\n"
                 "E door | C curtain | L lamp | F rocket | Esc quit\n";
    {
        World world;                               // destroyed before the context
        double last = glfwGetTime();
        while (!glfwWindowShouldClose(window)) {
            glfwPollEvents();
            if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);

            double now = glfwGetTime();
            float dt = glm::min((float)(now - last), 0.05f);
            last = now;

            int width, height;                     // read every frame, so resizing works
            glfwGetFramebufferSize(window, &width, &height);
            if (width == 0 || height == 0) continue;   // minimised

            world.update(dt, processInput(window));
            world.render((float)width / (float)height);
            glfwSwapBuffers(window);
        }
    }
    glfwTerminate();
    return 0;
}
