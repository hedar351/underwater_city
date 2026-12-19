#pragma once
#include "scene/Pose.h"
#include "scene/SceneObject.h"

// A square cabin: four walls, a gap for the door, a cone roof.
class CabinHouse : public SceneObject {
public:
    CabinHouse(ShapeLibrary& shapes, CollisionWorld& collision, glm::vec3 position, float yaw = 0.0f);
    void draw(Renderer& renderer) override;

private:
    ShapeLibrary& s;
    Pose pose;
};
