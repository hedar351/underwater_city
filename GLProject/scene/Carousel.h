#pragma once
#include "scene/Pose.h"
#include "scene/SceneObject.h"

// A merry-go-round: the platform turns, the horses go up and down, the roof stays still.
class Carousel : public SceneObject {
public:
    Carousel(ShapeLibrary& shapes, CollisionWorld& collision, glm::vec3 position, float yaw = 0.0f);
    void update(float dt, const Input&, const glm::vec3&) override;
    void draw(Renderer& renderer) override;

private:
    ShapeLibrary& s;
    Pose pose;
    float angle = 0, time = 0;
};
