#include "scene/HarbourOffice.h"
#include <cmath>
#include <glm/gtc/constants.hpp>

using glm::vec3;

namespace {
// centre and size of every wall piece, in LOCAL coordinates (the door side is +z). Used for drawing AND collision.
struct Piece { vec3 centre, size; };
const Piece WALLS[] = {
    { { 0, 1.5f, -2.5f },   { 6, 3, 0.25f } },        // back
    { { -3, 0.5f, 0 },      { 0.25f, 1, 5 } },        // left, under the window
    { { -3, 2.65f, 0 },     { 0.25f, 0.7f, 5 } },     // left, over the window
    { { 3, 0.5f, 0 },       { 0.25f, 1, 5 } },        // right, under the window
    { { 3, 2.65f, 0 },      { 0.25f, 0.7f, 5 } },     // right, over the window
    { { -2, 1.5f, 2.5f },   { 2, 3, 0.25f } },        // front, left of the door
    { { 2, 1.5f, 2.5f },    { 2, 3, 0.25f } },        // front, right of the door
    { { 0, 2.75f, 2.5f },   { 2, 0.5f, 0.25f } },     // above the door
};
const Piece GLASS[] = {
    { { -3, 1.65f, 0 },     { 0.06f, 1.3f, 5 } },
    { { 3, 1.65f, 0 },      { 0.06f, 1.3f, 5 } },
};
const vec3 LAMP(-2.4f, 1.6f, -1.3f);                  // the bulb of the desk lamp
const vec3 DESK(-1.7f, 0.475f, -1.6f), DESK_SIZE(1.9f, 0.95f, 0.9f);
const vec3 TABLE(1.5f, 0.525f, -0.8f), TABLE_SIZE(1.5f, 1.05f, 1.5f);
}

HarbourOffice::HarbourOffice(ShapeLibrary& shapes, CollisionWorld& col, vec3 position, float yaw)
    : s(shapes), collision(col), pose{ position, yaw }
{
    for (const Piece& p : WALLS) pose.addCollider(collision, p.centre, p.size);
    // glass is solid too, and the collider is as thick as the wall
    for (const Piece& p : GLASS) pose.addCollider(collision, p.centre, vec3(0.25f, p.size.y, p.size.z));
    doorCollider = pose.addCollider(collision, vec3(0, 1.25f, 2.5f), vec3(2, 2.5f, 0.2f));
    pose.addCollider(collision, DESK, DESK_SIZE);
    pose.addCollider(collision, TABLE, TABLE_SIZE);
}

void HarbourOffice::update(float dt, const Input& in, const vec3& user)
{
    time += dt;
    bool inside = glm::length(user - pose.at(vec3(0, 1.5f, 0))) < 5.0f;
    bool atDoor = glm::length(user - pose.at(vec3(0, 1.5f, 2.5f))) < 4.5f;
    if (atDoor && in.interact) doorOpen = !doorOpen;
    if (inside && in.lamp) lampOn = !lampOn;

    // the door turns towards the wanted angle at 120 degrees per second
    float wantedDoor = doorOpen ? 105.0f : 0.0f;
    doorAngle += glm::clamp(wantedDoor - doorAngle, -120.0f * dt, 120.0f * dt);
    collision.setEnabled(doorCollider, doorAngle < 60.0f);
}

void HarbourOffice::addLights(Renderer& r)
{
    if (lampOn) r.addLight({ pose.at(LAMP), vec3(1.0f, 0.85f, 0.55f) });
}

void HarbourOffice::draw(Renderer& r)
{
    Material wall;  wall.color = { 0.55f, 0.72f, 0.85f }; wall.texture = s.stone; wall.uvScale = { 2, 1 };
    Material floor; floor.color = { 0.60f, 0.42f, 0.27f }; floor.texture = s.wood; floor.uvScale = { 3, 3 };
    Material wood;  wood.color = { 0.50f, 0.30f, 0.17f }; wood.texture = s.wood;
    Material door;  door.color = { 0.62f, 0.22f, 0.16f }; door.texture = s.wood;
    Material roof;  roof.color = { 0.18f, 0.42f, 0.48f }; roof.specular = glm::vec3(0.5f); roof.shininess = 32;
    Material trim;  trim.color = { 0.98f, 0.90f, 0.78f };
    Material brass; brass.color = { 0.85f, 0.65f, 0.25f }; brass.specular = glm::vec3(0.8f); brass.shininess = 64;
    Material chart; chart.color = { 0.75f, 0.88f, 0.95f };
    Material glass; glass.color = { 0.6f, 0.85f, 1.0f }; glass.alpha = 0.25f; glass.specular = glm::vec3(1.0f); glass.shininess = 96;
    Material screen; screen.color = { 0.3f, 0.8f, 1.0f }; screen.emissive = 0.8f;
    Material bulb;  bulb.color = lampOn ? vec3(1.0f, 0.9f, 0.55f) : vec3(0.35f); bulb.emissive = lampOn ? 1.0f : 0.0f;

    for (const Piece& p : WALLS) r.draw(s.box, pose.place(p.centre, p.size), wall);
    for (const Piece& p : GLASS) r.draw(s.box, pose.place(p.centre, p.size), glass);
    r.draw(s.box, pose.place(vec3(0, 0.05f, 0), vec3(6.4f, 0.1f, 5.4f)), floor);
    r.draw(s.box, pose.place(vec3(0, 3.15f, 0), vec3(6.8f, 0.3f, 5.8f)), roof);

    // beacon on the roof: it blinks (emissive switches between bright and dim)
    Material beacon; beacon.color = { 1.0f, 0.3f, 0.2f }; beacon.emissive = std::sin(time * 3.0f) > 0 ? 1.0f : 0.15f;
    r.draw(s.cylinder, pose.place(vec3(0, 3.6f, 0), vec3(0.6f, 0.6f, 0.6f)), trim);
    r.draw(s.sphere, pose.place(vec3(0, 4.15f, 0), vec3(0.8f)), beacon);

    // door: turns around its left edge and opens inwards
    glm::mat4 hinge = pose.place(vec3(-1.0f, 0, 2.5f), vec3(1.0f), doorAngle);
    r.draw(s.box, hinge * place(vec3(1.0f, 1.25f, 0), vec3(2.0f, 2.5f, 0.1f)), door);
    r.draw(s.sphere, hinge * place(vec3(1.8f, 1.2f, 0.1f), vec3(0.12f)), brass);

    // desk with a screen, a chair and the lamp
    r.draw(s.box, pose.place(vec3(-1.7f, 0.9f, -1.6f), vec3(1.9f, 0.1f, 0.9f)), wood);
    r.draw(s.box, pose.place(vec3(-2.6f, 0.45f, -1.6f), vec3(0.1f, 0.85f, 0.9f)), wood);
    r.draw(s.box, pose.place(vec3(-0.8f, 0.45f, -1.6f), vec3(0.1f, 0.85f, 0.9f)), wood);
    r.draw(s.box, pose.place(vec3(-1.5f, 1.2f, -1.9f), vec3(0.55f, 0.35f, 0.05f)), screen);
    r.draw(s.box, pose.place(vec3(-1.7f, 0.5f, -0.7f), vec3(0.5f, 0.08f, 0.5f)), door);          // chair seat
    r.draw(s.box, pose.place(vec3(-1.7f, 0.8f, -0.47f), vec3(0.5f, 0.55f, 0.08f)), door);        // chair back
    r.draw(s.cylinder, pose.place(vec3(-1.7f, 0.25f, -0.7f), vec3(0.08f, 0.5f, 0.08f)), brass);  // chair leg
    r.draw(s.cylinder, pose.place(vec3(-2.4f, 1.2f, -1.3f), vec3(0.06f, 0.6f, 0.06f)), trim);    // lamp pole
    r.draw(s.sphere, pose.place(LAMP, vec3(0.3f)), bulb);

    // chart table with a map on it
    r.draw(s.cylinder, pose.place(vec3(1.5f, 0.5f, -0.8f), vec3(0.2f, 1.0f, 0.2f)), wood);
    r.draw(s.cylinder, pose.place(vec3(1.5f, 1.0f, -0.8f), vec3(1.5f, 0.1f, 1.5f)), wood);
    r.draw(s.box, pose.place(vec3(1.5f, 1.07f, -0.8f), vec3(1.1f, 0.02f, 0.8f), 20.0f), chart);

    // ship's wheel on the back wall: a ring and four bars (each bar is a diameter, so 8 spokes)
    glm::mat4 wheel = pose.place(vec3(1.5f, 2.0f, -2.3f), vec3(1.0f));
    r.draw(s.torus, glm::scale(wheel, vec3(1.1f)), brass);
    for (int k = 0; k < 4; k++)
        r.draw(s.box, glm::scale(glm::rotate(wheel, glm::radians(45.0f * k), vec3(0, 0, 1)), vec3(1.1f, 0.05f, 0.05f)), brass);
    r.draw(s.sphere, glm::scale(wheel, vec3(0.15f)), brass);
}
