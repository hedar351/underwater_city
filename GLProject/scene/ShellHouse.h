#pragma once
#include "scene/Pose.h"
#include "scene/SceneObject.h"

// Round house: walls, door (E), curtain (C), lamp (L), glass windows, furniture.
class ShellHouse : public SceneObject {
public:
    ShellHouse(ShapeLibrary& shapes, CollisionWorld& collision, glm::vec3 position, float yaw = 0.0f);
    void update(float dt, const Input& input, const glm::vec3& user) override;
    void addLights(Renderer& renderer) override;
    void draw(Renderer& renderer) override;

private:
    ShapeLibrary& s;
    CollisionWorld& collision;
    Pose pose;
    int doorCollider;
    bool doorOpen = false, lampOn = true, curtainClosed = false;
    float doorAngle = 0, curtain = 0.25f;
};
