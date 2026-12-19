#pragma once
#include "scene/Pose.h"
#include "scene/SceneObject.h"

// A tower of three cylinders with a cone on top. Outside only.
class TowerHouse : public SceneObject {
public:
    TowerHouse(ShapeLibrary& shapes, CollisionWorld& collision, glm::vec3 position, float yaw = 0.0f);
    void draw(Renderer& renderer) override;

private:
    ShapeLibrary& s;
    Pose pose;
};
