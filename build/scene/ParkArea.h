#pragma once
#include <cmath>
#include <glm/glm.hpp>

// Where the fun park is. Seabed uses it (flat ground, no rocks or weeds there) and World uses it
// to place the coral reef, so these numbers live in ONE place.
namespace park {
constexpr float CENTRE_X = 0.0f, CENTRE_Z = 42.0f, RADIUS = 16.0f;       // the flat ground of the park
constexpr float REEF_X = -30.0f, REEF_Z = 38.0f, REEF_RADIUS = 7.0f;     // the coral reef (the sand stays natural there)

// Rocks and weeds must stay out of the park and out of the reef. 'margin' is the size of the thing itself.
inline bool contains(float x, float z, float margin = 0.0f)
{
    return std::hypot(x - CENTRE_X, z - CENTRE_Z) < RADIUS + margin
        || std::hypot(x - REEF_X, z - REEF_Z) < REEF_RADIUS + margin;
}

// 0 inside the park, 1 far away from it. Seabed multiplies the dunes by it, so the ground is flat there.
inline float duneFactor(float x, float z)
{
    return glm::smoothstep(RADIUS, RADIUS + 8.0f, std::hypot(x - CENTRE_X, z - CENTRE_Z));
}
}
