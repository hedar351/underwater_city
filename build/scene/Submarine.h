#pragma once
#include "scene/SceneObject.h"

class Submarine : public SceneObject {
public:
    Submarine(ShapeLibrary& shapes, const CollisionWorld& collision, glm::vec3 position);
    void setDriven(bool value) { driven = value; }
    void update(float dt, const Input& input, const glm::vec3& user) override;
    void addLights(Renderer& renderer) override;
    void draw(Renderer& renderer) override;

    glm::vec3 seat() const { return pos + forward() * 1.0f + glm::vec3(0, 0.5f, 0); }
    float heading() const { return yaw; }

private:
    glm::vec3 forward() const;
    ShapeLibrary& s;
    const CollisionWorld& collision;
    glm::vec3 pos;
    float yaw = -90, propeller = 0;
    bool driven = false;
};
