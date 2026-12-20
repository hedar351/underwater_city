#pragma once
#include "scene/Pose.h"
#include "scene/SceneObject.h"

// The harbour master's office on the shore: walls with glass windows, a door (E), a desk lamp (L),
// a desk, a chart table, a ship's wheel on the wall and a blinking beacon on the roof.
class HarbourOffice : public SceneObject {
public:
    HarbourOffice(ShapeLibrary& shapes, CollisionWorld& collision, glm::vec3 position, float yaw = 0.0f);
    void update(float dt, const Input& input, const glm::vec3& user) override;
    void addLights(Renderer& renderer) override;
    void draw(Renderer& renderer) override;

private:
    ShapeLibrary& s;
    CollisionWorld& collision;
    Pose pose;
    int doorCollider;
    bool doorOpen = false, lampOn = true;
    float doorAngle = 0, time = 0;
};
