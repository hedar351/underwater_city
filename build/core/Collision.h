#pragma once
#include <glm/glm.hpp>
#include <functional>
#include <vector>

// A box that can be turned around the Y axis. Everything solid in the world registers one (or more).
struct Collider {
    glm::vec3 centre, half;            // half = half of the size
    float cosYaw = 1, sinYaw = 0;      // the turn, as cos and sin
    bool enabled = true;               // an open door switches its collider off
};

class CollisionWorld {
public:
    // returns an id that can be used with setEnabled
    int addBox(const glm::vec3& centre, const glm::vec3& size, float yawDegrees = 0.0f);
    void setEnabled(int id, bool enabled);
    void setGround(std::function<float(float, float)> height) { ground = std::move(height); }

    // Moves a sphere from 'from' towards 'to', one axis at a time so it slides along walls.
    glm::vec3 move(const glm::vec3& from, const glm::vec3& to, float radius) const;

private:
    bool hits(const glm::vec3& p, float radius) const;
    std::vector<Collider> boxes;
    std::function<float(float, float)> ground;
};
