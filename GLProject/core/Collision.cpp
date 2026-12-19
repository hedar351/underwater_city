#include "core/Collision.h"
#include <cmath>
#include <algorithm>

int CollisionWorld::addBox(const glm::vec3& c, const glm::vec3& s, float yawDegrees)
{
    float a = glm::radians(yawDegrees);
    boxes.push_back({ c, s * 0.5f, std::cos(a), std::sin(a) });
    return (int)boxes.size() - 1;
}

void CollisionWorld::setEnabled(int id, bool enabled) { boxes[id].enabled = enabled; }

bool CollisionWorld::hits(const glm::vec3& p, float radius) const
{
    for (const Collider& b : boxes) {
        if (!b.enabled) continue;
        // put the point into the box's own axes (undo the box's turn), then it is a plain box test
        glm::vec3 d = p - b.centre;
        glm::vec3 local(d.x * b.cosYaw - d.z * b.sinYaw, d.y, d.x * b.sinYaw + d.z * b.cosYaw);
        glm::vec3 closest = glm::clamp(local, -b.half, b.half);
        if (glm::length(local - closest) < radius) return true;
    }
    return false;
}

glm::vec3 CollisionWorld::move(const glm::vec3& from, const glm::vec3& to, float radius) const
{
    glm::vec3 p = from;
    // small steps, so a fast object cannot jump through a thin wall
    int steps = 1 + (int)(glm::length(to - from) / (radius * 0.5f));
    glm::vec3 step = (to - from) / (float)steps;
    bool stuck = hits(from, radius);                  // e.g. a door closed on us: let us walk out
    for (int s = 0; s < steps; s++)
        for (int axis = 0; axis < 3; axis++) {
            glm::vec3 next = p;
            next[axis] += step[axis];
            if (stuck || !hits(next, radius)) p = next;
        }
    if (ground) p.y = std::max(p.y, ground(p.x, p.z) + radius);
    p.y = std::min(p.y, 30.0f);                       // water surface and world borders
    p.x = glm::clamp(p.x, -58.0f, 58.0f);
    p.z = glm::clamp(p.z, -58.0f, 58.0f);
    return p;
}
