#pragma once
#include <memory>
#include <vector>
#include "core/CameraRig.h"
#include "scene/SceneObject.h"
#include "scene/Submarine.h"

class World {
public:
    World();
    void update(float dt, const Input& input);
    void render(float aspect);
    const CameraRig& camera() const { return rig; }

private:
    ShapeLibrary shapes;
    CollisionWorld collision;
    Renderer renderer;
    CameraRig rig;
    std::vector<std::unique_ptr<SceneObject>> objects;
    Submarine* submarine = nullptr;        // also stored in objects
};
