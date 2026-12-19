#include "scene/TowerHouse.h"

using glm::vec3;

namespace {
// every level: bottom height, height, radius
struct Level { float y, height, radius; };
const Level LEVELS[] = { { 0.0f, 3.0f, 3.0f }, { 3.0f, 2.5f, 2.4f }, { 5.5f, 2.0f, 1.8f } };
}

TowerHouse::TowerHouse(ShapeLibrary& shapes, CollisionWorld& collision, vec3 position, float yaw)
    : s(shapes), pose{ position, yaw }
{
    for (const Level& l : LEVELS) {       // two crossing boxes per level, a rough circle
        vec3 centre(0, l.y + l.height / 2, 0);
        pose.addCollider(collision, centre, vec3(2 * l.radius, l.height, l.radius));
        pose.addCollider(collision, centre, vec3(l.radius, l.height, 2 * l.radius));
    }
}

void TowerHouse::draw(Renderer& r)
{
    Material wall; wall.color = { 0.6f, 0.75f, 0.85f }; wall.texture = s.stone; wall.uvScale = { 3, 1 };
    Material roof; roof.color = { 0.3f, 0.55f, 0.65f }; roof.specular = glm::vec3(0.6f); roof.shininess = 48;
    Material door; door.color = { 0.35f, 0.2f, 0.1f };  door.texture = s.wood;
    Material lit;  lit.color = { 1.0f, 0.85f, 0.45f };  lit.emissive = 1.0f;

    for (const Level& l : LEVELS) {
        float d = 2 * l.radius;
        r.draw(s.cylinder, pose.place(vec3(0, l.y + l.height / 2, 0), vec3(d, l.height, d)), wall);
        if (l.y > 0)   // a lit window on the front of the upper levels
            r.draw(s.box, pose.place(vec3(0, l.y + l.height / 2, l.radius), vec3(0.7f, 0.9f, 0.15f)), lit);
    }
    r.draw(s.box, pose.place(vec3(0, 1.0f, 3.0f), vec3(1.2f, 2.0f, 0.2f)), door);          // door
    r.draw(s.cone, pose.place(vec3(0, 8.7f, 0), vec3(4.4f, 2.4f, 4.4f)), roof);            // roof
    r.draw(s.sphere, pose.place(vec3(0, 10.0f, 0), vec3(0.5f)), lit);                       // lantern on the tip
}
