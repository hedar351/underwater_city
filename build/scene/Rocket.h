#pragma once
#include "scene/SceneObject.h"

class Rocket : public SceneObject {
public:
    Rocket(ShapeLibrary& shapes, CollisionWorld& collision, glm::vec3 position);
    void update(float dt, const Input& input, const glm::vec3& user) override;
    void addLights(Renderer& renderer) override;
    void draw(Renderer& renderer) override;

private:
    glm::vec3 current() const;
    ShapeLibrary& s;
    glm::vec3 pad;
    bool flying = false;
    float t = 0;
};
