#pragma once
#include <cmath>
#include <glm/glm.hpp>

// Where the harbour is. Seabed uses it (flat shore, no rocks or weeds there) and the harbour
// classes use it to place the pier, so these numbers live in ONE place.
namespace harbour {
constexpr float PIER_X = 14.0f;      // the pier runs along z at this x
constexpr float SHORE_Z = -28.0f;    // where the pier leaves the sand
constexpr float HEAD_Z = -40.0f;     // middle of the T head, above the middle of the trench
constexpr float DECK_Y = 1.0f;       // top of the wooden deck

// The rectangle that rocks and weeds must stay out of. 'margin' is the size of the thing itself.
inline bool contains(float x, float z, float margin = 0.0f)
{
    return x > 2.0f - margin && x < 28.0f + margin && z > -46.0f - margin && z < -20.0f + margin;
}

// 0 on the harbour shore, 1 far away from it. Seabed multiplies the dunes by it, so the sand is flat there.
inline float duneFactor(float x, float z)
{
    float away = std::sqrt((x - PIER_X) * (x - PIER_X) + (z + 24.0f) * (z + 24.0f));   // distance from (14, -24)
    return glm::smoothstep(14.0f, 22.0f, away);
}
}
