#pragma once
#include "scene/SceneObject.h"

// A small coral reef: clusters of tube corals that sway, round brain corals and an arch to walk through.
class CoralReef : public SceneObject {
public:
    CoralReef(ShapeLibrary& shapes, CollisionWorld& collision, glm::vec3 centre);
    void update(float dt, const Input&, const glm::vec3&) override { time += dt; }
    void draw(Renderer& renderer) override;

private:
    ShapeLibrary& s;
    glm::vec3 centre;
    float time = 0;
};
