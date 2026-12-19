#include "scene/World.h"
#include <glm/gtc/matrix_transform.hpp>
#include "scene/Rocket.h"
#include "scene/Seabed.h"
#include <cmath>
#include "scene/CabinHouse.h"
#include "scene/HelmetHouse.h"
#include "scene/Pose.h"
#include "scene/ShellHouse.h"
#include "scene/TowerHouse.h"

using glm::vec3;

World::World()
{
    objects.push_back(std::make_unique<Seabed>(shapes, collision));
    // region 1: the house district.
  
    const vec3 middle(0, 0, 0);
    const float ARC_RADIUS = 15.0f;
    auto onArc = [&](float degrees) {
        float a = glm::radians(degrees);
        return vec3(ARC_RADIUS * std::cos(a), 0, ARC_RADIUS * std::sin(a));
    };
    vec3 p;
    p = onArc(100); objects.push_back(std::make_unique<TowerHouse>(shapes, collision, p, facing(p, middle)));
    p = onArc(140); objects.push_back(std::make_unique<ShellHouse>(shapes, collision, p, facing(p, middle)));
    p = onArc(180); objects.push_back(std::make_unique<HelmetHouse>(shapes, collision, p, facing(p, middle)));
    p = onArc(220); objects.push_back(std::make_unique<ShellHouse>(shapes, collision, p, facing(p, middle)));
    p = onArc(260); objects.push_back(std::make_unique<CabinHouse>(shapes, collision, p, facing(p, middle)));
    // region 2: restaurant  -> new class here
    // region 3: fun park    -> new class here
    // region 4: harbour
    auto sub = std::make_unique<Submarine>(shapes, collision, vec3(4, 1.8f, 6));
    submarine = sub.get();
    objects.push_back(std::move(sub));
    objects.push_back(std::make_unique<Rocket>(shapes, collision, vec3(11, 0, -6)));
}

void World::update(float dt, const Input& input)
{
    rig.update(input, dt, collision);
    submarine->setDriven(rig.mode() == CameraMode::DriverSeat);
    for (auto& o : objects) o->update(dt, input, rig.position());
    if (rig.mode() == CameraMode::DriverSeat) rig.sit(submarine->seat(), submarine->heading());
}

void World::render(float aspect)
{
    renderer.clearLights();
    for (auto& o : objects) o->addLights(renderer);
    glm::mat4 projection = glm::perspective(glm::radians(55.0f), aspect, 0.1f, 200.0f);
    renderer.begin(rig.view(), projection, rig.position());
    for (auto& o : objects) o->draw(renderer);
    renderer.end();
}
