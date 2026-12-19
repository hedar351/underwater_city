#pragma once
#include <vector>
#include "scene/SceneObject.h"

class Seabed : public SceneObject {
public:
    Seabed(ShapeLibrary& shapes, CollisionWorld& collision);
    static float height(float x, float z);
    void update(float dt, const Input&, const glm::vec3&) override { time += dt; }
    void draw(Renderer& renderer) override;

private:
    struct Item { glm::vec3 position, size; float turn; };
    ShapeLibrary& s;
    Shape ground;
    std::vector<Item> rocks, weeds;
    float time = 0;
};
