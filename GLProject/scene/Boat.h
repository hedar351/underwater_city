#pragma once
#include "scene/SceneObject.h"

// A small boat that is tied up at the harbour. It does not sail, it only rocks on the water.
class Boat : public SceneObject {
public:
    Boat(ShapeLibrary& shapes, glm::vec3 position, float yaw) : s(shapes), home(position), heading(yaw) {}
    void update(float dt, const Input&, const glm::vec3&) override { time += dt; }
    void draw(Renderer& renderer) override;

private:
    ShapeLibrary& s;
    glm::vec3 home;        // where it is tied up
    float heading;         // yaw in degrees: 90 = the nose points to +x
    float time = 0;
};