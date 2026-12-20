#include "scene/TicketKiosk.h"
#include <cmath>

using glm::vec3;

namespace {
// centre and size of every wall piece, in LOCAL coordinates (the window side is +z). Used for drawing AND collision.
struct Piece { vec3 centre, size; };
const Piece WALLS[] = {
    { { 0, 1.3f, -1.5f },     { 4, 2.6f, 0.2f } },        // back
    { { -2, 1.3f, 0 },        { 0.2f, 2.6f, 3 } },        // left
    { { 2, 1.3f, -0.65f },    { 0.2f, 2.6f, 1.7f } },     // right, behind the door
    { { 2, 1.3f, 1.35f },     { 0.2f, 2.6f, 0.3f } },     // right, in front of the door
    { { 2, 2.3f, 0.7f },      { 0.2f, 0.6f, 1.0f } },     // right, above the door
    { { 0, 0.5f, 1.5f },      { 4, 1.0f, 0.2f } },        // front, under the window
    { { 0, 2.3f, 1.5f },      { 4, 0.6f, 0.2f } },        // front, over the window
    { { -1.6f, 1.5f, 1.5f },  { 0.8f, 1.0f, 0.2f } },     // front, left of the window
    { { 1.6f, 1.5f, 1.5f },   { 0.8f, 1.0f, 0.2f } },     // front, right of the window
};
const Piece WINDOW = { { 0, 1.5f, 1.5f }, { 2.4f, 1.0f, 0.05f } };
const vec3 BULB(0, 2.2f, 0);                               // the ceiling lamp
const vec3 TABLE(0, 0.45f, 0.95f), TABLE_SIZE(1.6f, 0.9f, 0.55f);
}

TicketKiosk::TicketKiosk(ShapeLibrary& shapes, CollisionWorld& col, vec3 position, float yaw)
    : s(shapes), collision(col), pose{ position, yaw }
{
    for (const Piece& p : WALLS) pose.addCollider(collision, p.centre, p.size);
    pose.addCollider(collision, WINDOW.centre, vec3(WINDOW.size.x, WINDOW.size.y, 0.2f));     // the glass is solid too
    doorCollider = pose.addCollider(collision, vec3(2.0f, 1.0f, 0.7f), vec3(0.2f, 2.0f, 1.0f));
    pose.addCollider(collision, TABLE, TABLE_SIZE);
}

void TicketKiosk::update(float dt, const Input& in, const vec3& user)
{
    time += dt;
    bool atDoor = glm::length(user - pose.at(vec3(2.4f, 1.2f, 0.7f))) < 3.5f;
    bool inside = glm::length(user - pose.at(vec3(0, 1.2f, 0))) < 3.0f;
    if (atDoor && in.interact) doorOpen = !doorOpen;
    if (inside && in.lamp) lampOn = !lampOn;

    float wantedDoor = doorOpen ? 100.0f : 0.0f;
    doorAngle += glm::clamp(wantedDoor - doorAngle, -120.0f * dt, 120.0f * dt);
    collision.setEnabled(doorCollider, doorAngle < 60.0f);
}

void TicketKiosk::addLights(Renderer& r)
{
    if (lampOn) r.addLight({ pose.at(BULB), vec3(1.0f, 0.85f, 0.55f) });
}

void TicketKiosk::draw(Renderer& r)
{
    Material wall;   wall.color = { 0.98f, 0.80f, 0.85f }; wall.texture = s.stone; wall.uvScale = { 2, 1 };
    Material floor;  floor.color = { 0.60f, 0.42f, 0.27f }; floor.texture = s.wood; floor.uvScale = { 2, 2 };
    Material wood;   wood.color = { 0.55f, 0.32f, 0.18f }; wood.texture = s.wood;
    Material roof;   roof.color = { 0.30f, 0.55f, 0.80f };
    Material red;    red.color = { 0.90f, 0.25f, 0.25f };
    Material white;  white.color = { 0.97f, 0.97f, 0.97f };
    Material yellow; yellow.color = { 0.97f, 0.80f, 0.20f };
    Material metal;  metal.color = { 0.55f, 0.58f, 0.62f }; metal.specular = glm::vec3(0.7f); metal.shininess = 64;
    Material screen; screen.color = { 0.3f, 0.8f, 1.0f }; screen.emissive = 0.8f;
    Material glass;  glass.color = { 0.6f, 0.85f, 1.0f }; glass.alpha = 0.25f; glass.specular = glm::vec3(1.0f); glass.shininess = 96;
    Material bulb;   bulb.color = lampOn ? vec3(1.0f, 0.9f, 0.55f) : vec3(0.35f); bulb.emissive = lampOn ? 1.0f : 0.0f;
    Material blink;  blink.color = { 1.0f, 0.9f, 0.55f }; blink.emissive = std::sin(time * 4.0f) > 0 ? 1.0f : 0.2f;

    for (const Piece& p : WALLS) r.draw(s.box, pose.place(p.centre, p.size), wall);
    r.draw(s.box, pose.place(WINDOW.centre, WINDOW.size), glass);
    r.draw(s.box, pose.place(vec3(0, 0.05f, 0), vec3(4.2f, 0.1f, 3.2f)), floor);

    // roof, sign and a flag that waves
    r.draw(s.box, pose.place(vec3(0, 2.7f, 0), vec3(4.6f, 0.2f, 3.6f)), roof);
    r.draw(s.box, pose.place(vec3(0, 3.15f, 1.7f), vec3(2.4f, 0.5f, 0.1f)), yellow);
    r.draw(s.sphere, pose.place(vec3(-1.0f, 3.15f, 1.78f), vec3(0.2f)), blink);
    r.draw(s.sphere, pose.place(vec3(1.0f, 3.15f, 1.78f), vec3(0.2f)), blink);
    r.draw(s.cylinder, pose.place(vec3(1.8f, 3.3f, -1.2f), vec3(0.05f, 1.2f, 0.05f)), metal);
    r.draw(s.box, pose.place(vec3(2.1f, 3.7f, -1.2f), vec3(0.6f, 0.35f, 0.02f), 15.0f * std::sin(time * 3.0f)), red);

    // awning over the window: 5 stripes, red and white, sloping down to the front
    for (int i = 0; i < 5; i++) {
        glm::mat4 stripe = glm::rotate(pose.place(vec3(-1.76f + 0.88f * i, 2.45f, 2.0f), vec3(1.0f)), glm::radians(20.0f), vec3(1, 0, 0));
        r.draw(s.box, glm::scale(stripe, vec3(0.88f, 0.08f, 1.2f)), i % 2 ? white : red);
    }
    r.draw(s.box, pose.place(vec3(0, 1.05f, 1.85f), vec3(2.6f, 0.08f, 0.5f)), wood);           // the shelf outside the window

    // door: turns around its front edge and opens outwards
    glm::mat4 hinge = pose.place(vec3(2.0f, 0, 0.2f), vec3(1.0f), doorAngle);
    r.draw(s.box, hinge * place(vec3(0, 1.0f, 0.5f), vec3(0.1f, 2.0f, 1.0f)), wood);
    r.draw(s.sphere, hinge * place(vec3(-0.1f, 1.0f, 0.85f), vec3(0.1f)), metal);

    // inside: table with a ticket machine, a stool, a lamp and two posters
    r.draw(s.box, pose.place(TABLE, TABLE_SIZE), wood);
    r.draw(s.box, pose.place(vec3(-0.4f, 1.05f, 0.95f), vec3(0.5f, 0.3f, 0.4f)), metal);
    r.draw(s.box, pose.place(vec3(-0.4f, 1.12f, 0.74f), vec3(0.35f, 0.18f, 0.03f)), screen);
    for (int i = 0; i < 3; i++) {
        Material ticket; ticket.color = i == 1 ? vec3(0.3f, 0.7f, 0.95f) : vec3(0.95f, 0.8f, 0.3f);
        r.draw(s.box, pose.place(vec3(0.3f + 0.12f * i, 0.92f + 0.02f * i, 0.95f), vec3(0.2f, 0.02f, 0.12f), 10.0f * i), ticket);
    }
    r.draw(s.cylinder, pose.place(vec3(0, 0.275f, 0.1f), vec3(0.4f, 0.55f, 0.4f)), red);       // stool
    r.draw(s.cylinder, pose.place(vec3(0, 2.4f, 0), vec3(0.03f, 0.4f, 0.03f)), metal);         // lamp cord
    r.draw(s.sphere, pose.place(BULB, vec3(0.3f)), bulb);
    r.draw(s.box, pose.place(vec3(-1.0f, 1.6f, -1.38f), vec3(1.0f, 0.7f, 0.03f)), yellow);
    r.draw(s.box, pose.place(vec3(0.7f, 1.5f, -1.38f), vec3(0.7f, 0.9f, 0.03f)), roof);
}
