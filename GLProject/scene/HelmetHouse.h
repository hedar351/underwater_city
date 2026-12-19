#pragma once
#include "scene/Pose.h"
#include "scene/SceneObject.h"

// A diving helmet: a brass sphere with a glass window. Outside only.
class HelmetHouse : public SceneObject {
public:
    HelmetHouse(ShapeLibrary& shapes, CollisionWorld& collision, glm::vec3 position, float yaw = 0.0f);
    void draw(Renderer& renderer) override;

private:
    ShapeLibrary& s;
    Pose pose;
};
