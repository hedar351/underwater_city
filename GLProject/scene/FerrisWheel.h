#pragma once
#include "scene/Pose.h"
#include "scene/SceneObject.h"

// A ferris wheel: two A-frame legs, a wheel that turns, and six cabins that stay upright.
class FerrisWheel : public SceneObject {
public:
    FerrisWheel(ShapeLibrary& shapes, CollisionWorld& collision, glm::vec3 position, float yaw = 0.0f);
    void update(float dt, const Input&, const glm::vec3&) override;
    void draw(Renderer& renderer) override;

private:
    ShapeLibrary& s;
    Pose pose;
    float angle = 0;           // how far the wheel has turned, in degrees
};
