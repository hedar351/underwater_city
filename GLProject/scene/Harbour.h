#pragma once
#include <vector>
#include "scene/Pose.h"
#include "scene/SceneObject.h"

// The pier over the trench: a wooden walkway, a T shaped head above the deepest part,
// piles that stand on the trench floor, railings, a crane that turns, crates, barrels and two lamp posts.
class Harbour : public SceneObject {
public:
    Harbour(ShapeLibrary& shapes, CollisionWorld& collision);
    void update(float dt, const Input&, const glm::vec3&) override { time += dt; }
    void addLights(Renderer& renderer) override;
    void draw(Renderer& renderer) override;

private:
    ShapeLibrary& s;
    Pose pose;
    std::vector<float> pileLengths;     // one per pile, measured once from the seabed
    float time = 0;
};
