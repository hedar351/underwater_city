#include "scene/ShellHouse.h"
#include <cmath>
#include <glm/gtc/constants.hpp>

using glm::vec3;

namespace {
const int SEGMENTS = 16;               // the round wall is made of 16 flat pieces
const float RADIUS = 4.0f, HEIGHT = 3.0f, WIDTH = 1.62f;
const int DOOR = 4, WINDOW_A = 2, WINDOW_B = 6;

float angleOf(int i) { return 360.0f * i / SEGMENTS; }
// a point on the circle, in LOCAL coordinates
vec3 around(float degrees, float radius)
{
    return { radius * cos(glm::radians(degrees)), 0, radius * sin(glm::radians(degrees)) };
}
}

ShellHouse::ShellHouse(ShapeLibrary& shapes, CollisionWorld& col, vec3 position, float yaw)
    : s(shapes), collision(col), pose{ position, yaw }
{
    for (int i = 0; i < SEGMENTS; i++) {
        if (i == DOOR) continue;
        float a = angleOf(i);
        pose.addCollider(collision, around(a, RADIUS) + vec3(0, HEIGHT / 2, 0), vec3(WIDTH, HEIGHT, 0.3f), 90.0f - a);
    }
    doorCollider = pose.addCollider(collision, vec3(0, 1.3f, RADIUS), vec3(1.5f, 2.6f, 0.3f));
    pose.addCollider(collision, vec3(-2.0f, 0.4f, -1.2f), vec3(1.6f, 0.8f, 2.6f));   // bed
    pose.addCollider(collision, vec3(1.8f, 0.5f, -1.4f), vec3(1.4f, 1.0f, 1.4f));    // table
}

void ShellHouse::update(float dt, const Input& in, const vec3& user)
{
    bool inHouse = glm::length(user - pose.at(vec3(0, 1.5f, 0))) < RADIUS + 3.0f;
    bool atDoor = glm::length(user - pose.at(vec3(0, 1.5f, RADIUS))) < 4.5f;
    if (atDoor && in.interact) doorOpen = !doorOpen;
    if (inHouse && in.lamp) lampOn = !lampOn;
    if (inHouse && in.curtain) curtainClosed = !curtainClosed;

    // animate towards the wanted state
    float wantedDoor = doorOpen ? 105.0f : 0.0f, wantedCurtain = curtainClosed ? 1.0f : 0.25f;
    doorAngle += glm::clamp(wantedDoor - doorAngle, -120.0f * dt, 120.0f * dt);
    curtain += glm::clamp(wantedCurtain - curtain, -1.0f * dt, 1.0f * dt);
    collision.setEnabled(doorCollider, doorAngle < 60.0f);
}

void ShellHouse::addLights(Renderer& r)
{
    if (lampOn) r.addLight({ pose.at(vec3(1.8f, 1.9f, -1.4f)), vec3(1.0f, 0.75f, 0.45f) });
}

void ShellHouse::draw(Renderer& r)
{
    Material wall;   wall.color = { 0.95f, 0.66f, 0.55f }; wall.texture = s.stone; wall.uvScale = { 1, 2 };
    Material floor;  floor.color = { 0.65f, 0.45f, 0.28f }; floor.texture = s.wood; floor.uvScale = { 4, 4 };
    Material wood = floor; wood.uvScale = { 1, 1 }; wood.color = { 0.55f, 0.32f, 0.18f };
    Material roof;   roof.color = { 0.93f, 0.52f, 0.60f }; roof.specular = glm::vec3(0.6f); roof.shininess = 48;
    Material trim;   trim.color = { 0.98f, 0.88f, 0.78f };
    Material glass;  glass.color = { 0.6f, 0.85f, 1.0f }; glass.alpha = 0.25f; glass.specular = glm::vec3(1.0f); glass.shininess = 96;
    Material cloth;  cloth.color = { 0.25f, 0.55f, 0.45f };
    Material sheet;  sheet.color = { 0.35f, 0.45f, 0.85f };

    r.draw(s.cylinder, pose.place(vec3(0, 0.03f, 0), vec3(8.2f, 0.06f, 8.2f)), floor);

    for (int i = 0; i < SEGMENTS; i++) {
        float a = angleOf(i), turn = 90.0f - a;
        vec3 c = around(a, RADIUS);
        auto piece = [&](float y0, float y1, const Material& m, float thickness) {
            r.draw(s.box, pose.place(c + vec3(0, (y0 + y1) / 2, 0), vec3(WIDTH, y1 - y0, thickness), turn), m);
        };
        if (i == DOOR) {
            piece(2.6f, HEIGHT, wall, 0.3f);
        } else if (i == WINDOW_A || i == WINDOW_B) {
            piece(0, 1.0f, wall, 0.3f);
            piece(2.3f, HEIGHT, wall, 0.3f);
            piece(1.0f, 2.3f, glass, 0.06f);
            // curtain on the inside of the glass
            vec3 in = around(a, RADIUS - 0.25f);
            r.draw(s.box, pose.place(in + vec3(0, 1.65f, 0), vec3(WIDTH * 0.95f * curtain, 1.4f, 0.05f), turn), cloth);
        } else {
            piece(0, HEIGHT, wall, 0.3f);
        }
    }

    // roof: a dome, a rim, and a spiral that gets smaller like a sea shell
    r.draw(s.dome, pose.place(vec3(0, HEIGHT, 0), vec3(8.8f, 6.0f, 8.8f)), roof);
    glm::mat4 rim = glm::rotate(pose.place(vec3(0, HEIGHT, 0), vec3(1.0f)), glm::half_pi<float>(), vec3(1, 0, 0));
    r.draw(s.torus, glm::scale(rim, vec3(8.7f, 8.7f, 2.5f)), trim);
    for (int k = 0; k < 14; k++) {
        float size = 3.0f - k * 0.19f;
        vec3 p = around(k * 48.0f, 1.3f - k * 0.09f) + vec3(0, HEIGHT + 2.6f + k * 0.17f, 0);
        r.draw(s.sphere, pose.place(p, vec3(size)), k % 2 ? trim : roof);
    }

    // door turns around its left edge
    glm::mat4 hinge = pose.place(vec3(-0.75f, 0, RADIUS), vec3(1.0f), doorAngle);      // opens inwards
    r.draw(s.box, hinge * place(vec3(0.75f, 1.3f, 0), vec3(1.5f, 2.6f, 0.12f)), wood);
    r.draw(s.sphere, hinge * place(vec3(1.3f, 1.3f, 0.1f), vec3(0.14f)), trim);

    // bed
    r.draw(s.box, pose.place(vec3(-2.0f, 0.35f, -1.2f), vec3(1.6f, 0.4f, 2.6f)), wood);
    r.draw(s.box, pose.place(vec3(-2.0f, 0.65f, -1.0f), vec3(1.5f, 0.2f, 2.2f)), sheet);
    r.draw(s.sphere, pose.place(vec3(-2.0f, 0.8f, -2.1f), vec3(1.0f, 0.3f, 0.5f)), trim);
    // table
    r.draw(s.cylinder, pose.place(vec3(1.8f, 0.5f, -1.4f), vec3(0.2f, 1.0f, 0.2f)), wood);
    r.draw(s.cylinder, pose.place(vec3(1.8f, 1.0f, -1.4f), vec3(1.4f, 0.1f, 1.4f)), wood);
    // lamp
    r.draw(s.cylinder, pose.place(vec3(1.8f, 1.3f, -1.4f), vec3(0.08f, 0.5f, 0.08f)), trim);
    Material bulb; bulb.color = lampOn ? vec3(1.0f, 0.9f, 0.55f) : vec3(0.35f); bulb.emissive = lampOn ? 1.0f : 0.0f;
    r.draw(s.sphere, pose.place(vec3(1.8f, 1.7f, -1.4f), vec3(0.4f)), bulb);
}
