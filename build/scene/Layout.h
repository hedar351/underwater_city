#pragma once
#include <glm/glm.hpp>

// Where the big regions stand. World, Seabed and the regions all read these numbers,
// so a region can be moved by changing ONE line here.
namespace layout {

// Region 2: restaurant + plaza. The restaurant door faces the middle of the world.
const glm::vec3 RESTAURANT(30.0f, 0.0f, 3.0f);
// Seabed keeps the ground flat and free of rocks and weeds up to this distance from it.
const float RESTAURANT_FLAT = 17.0f;      // completely flat
const float RESTAURANT_FADE = 27.0f;      // dunes are back at full size from here

}
