#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "core/Shape.h"
#include "tools/Cube.h"
#include "tools/Textures.h"

struct ShapeLibrary {
    Cube box{ glm::vec3(0.0f), 1.0f, glm::vec3(1.0f) };      
    Shape sphere = Shape::sphere();
    Shape dome = Shape::sphere(90.0f);
    Shape cylinder = Shape::cylinder();
    Shape cone = Shape::cylinder(0.0f);
    Shape torus = Shape::torus();
    unsigned int sand = loadTextures({ "./textures/sand.jpg" })[0];
    unsigned int wood = loadTextures({ "./textures/wood.jpg" })[0];
    unsigned int stone = loadTextures({ "./textures/stone.jpg" })[0];
};

// translate * rotate(around Y, degrees) * scale
inline glm::mat4 place(glm::vec3 position, glm::vec3 size, float yaw = 0.0f)
{
    glm::mat4 m = glm::translate(glm::mat4(1.0f), position);
    m = glm::rotate(m, glm::radians(yaw), glm::vec3(0, 1, 0));
    return glm::scale(m, size);
}
