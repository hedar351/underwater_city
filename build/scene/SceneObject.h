#pragma once
#include "core/Collision.h"
#include "core/Input.h"
#include "core/Renderer.h"
#include "scene/ShapeLibrary.h"

class SceneObject {
public:
    virtual ~SceneObject() = default;
    virtual void update(float dt, const Input& input, const glm::vec3& user) {}
    virtual void addLights(Renderer& renderer) {}
    virtual void draw(Renderer& renderer) = 0;
};
