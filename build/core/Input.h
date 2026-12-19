#pragma once
#include <glm/glm.hpp>

// A plain snapshot of the keyboard and mouse, so the scene does not depend on GLFW.
struct Input {
    bool forward = false, back = false, left = false, right = false;
    bool up = false, down = false, fast = false;
    // true only in the frame the key was pressed
    bool interact = false, lamp = false, curtain = false, launch = false;
    int cameraMode = 0;                // 1, 2, 3 or 0 for "no change"
    glm::vec2 look{ 0 };               // mouse movement in pixels
    float scroll = 0;
};
