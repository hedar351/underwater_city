#include "scene/FerrisWheel.h"
#include <cmath>
#include <glm/gtc/constants.hpp>

using glm::vec3;

namespace {
// LOCAL coordinates: the origin is on the ground under the hub. The wheel stands in the XY plane, so it faces +z.
const float RADIUS = 6.5f, HUB_Y = 8.5f;
const float SIDE = 1.0f;                  // the two rims are at z = -SIDE and z = +SIDE
const int SEATS = 6, SEGMENTS = 16;       // 6 cabins, and each rim is made of 16 flat pieces
const float FOOT = 3.5f, LEG_Z = 1.5f;    // the legs stand at x = -FOOT and +FOOT, in two frames at z = -LEG_Z and +LEG_Z
const float SPEED = 10.0f;                // degrees per second

// a point on the rim, in the wheel's own coordinates
vec3 onRim(float degrees, float z = 0.0f)
{
    float a = glm::radians(degrees);
    return { RADIUS * std::cos(a), RADIUS * std::sin(a), z };
}
}

FerrisWheel::FerrisWheel(ShapeLibrary& shapes, CollisionWorld& collision, vec3 position, float yaw)
    : s(shapes), pose{ position, yaw }
{
    // a collider can only turn around Y, but the legs are slanted: so each leg gets 4 small boxes along it
    for (int side = -1; side <= 1; side += 2)
        for (int frame = -1; frame <= 1; frame += 2)
            for (int i = 0; i < 4; i++) {
                float t = 0.15f + 0.25f * i;                      // how far up the leg: 0 = foot, 1 = hub
                pose.addCollider(collision, vec3(side * FOOT * (1 - t), HUB_Y * t, frame * LEG_Z), vec3(0.6f));
            }
}

void FerrisWheel::update(float dt, const Input&, const vec3&)
{
    angle += SPEED * dt;
}

void FerrisWheel::draw(Renderer& r)
{
    Material leg;   leg.color = { 0.25f, 0.45f, 0.75f };
    Material steel; steel.color = { 0.85f, 0.87f, 0.92f }; steel.specular = glm::vec3(0.7f); steel.shininess = 64;
    Material rim;   rim.color = { 0.95f, 0.35f, 0.40f };
    Material glass; glass.color = { 0.6f, 0.85f, 1.0f }; glass.alpha = 0.3f; glass.specular = glm::vec3(1.0f); glass.shininess = 96;
    const vec3 CABIN_COLOURS[] = { { 0.95f, 0.75f, 0.15f }, { 0.30f, 0.75f, 0.45f }, { 0.65f, 0.40f, 0.85f } };

    // the A-frames: each leg is a slanted box, so we turn it around Z by the lean angle
    float legLength = std::sqrt(FOOT * FOOT + HUB_Y * HUB_Y);
    float lean = glm::degrees(std::atan2(FOOT, HUB_Y));
    for (int side = -1; side <= 1; side += 2)
        for (int frame = -1; frame <= 1; frame += 2) {
            glm::mat4 m = glm::rotate(pose.place(vec3(side * FOOT / 2, HUB_Y / 2, frame * LEG_Z), vec3(1.0f)),
                                      glm::radians(side * lean), vec3(0, 0, 1));
            r.draw(s.box, glm::scale(m, vec3(0.35f, legLength, 0.35f)), leg);
        }
    for (int frame = -1; frame <= 1; frame += 2)
        r.draw(s.box, pose.place(vec3(0, 0.15f, frame * LEG_Z), vec3(2 * FOOT, 0.3f, 0.3f)), leg);    // beam on the ground
    r.draw(s.box, pose.place(vec3(0, HUB_Y, 0), vec3(0.3f, 0.3f, 2 * LEG_Z + 0.6f)), steel);          // axle

    // HIERARCHY: 'wheel' is the parent. Everything fixed to the wheel is drawn as  wheel * (its own place).
    glm::mat4 wheel = glm::rotate(pose.place(vec3(0, HUB_Y, 0), vec3(1.0f)), glm::radians(angle), vec3(0, 0, 1));

    glm::mat4 hub = glm::rotate(wheel, glm::half_pi<float>(), vec3(1, 0, 0));     // a cylinder lying along z
    r.draw(s.cylinder, glm::scale(hub, vec3(1.0f, 2.4f, 1.0f)), steel);

    float chord = 2 * RADIUS * std::sin(glm::pi<float>() / SEGMENTS) * 1.03f;     // length of one flat piece of the rim
    for (int z = -1; z <= 1; z += 2) {
        for (int i = 0; i < SEGMENTS; i++) {
            float a = 360.0f * i / SEGMENTS;
            // a piece lies along the tangent: its long side (Y) is turned by the same angle as the point
            glm::mat4 piece = glm::rotate(wheel * glm::translate(glm::mat4(1.0f), onRim(a, z * SIDE)), glm::radians(a), vec3(0, 0, 1));
            r.draw(s.box, glm::scale(piece, vec3(0.25f, chord, 0.25f)), rim);
            // lights on the rim: they blink one after the other
            Material bulb; bulb.color = { 1.0f, 0.9f, 0.55f };
            bulb.emissive = ((int)(angle / 15.0f) + i) % 2 ? 1.0f : 0.25f;
            r.draw(s.sphere, wheel * place(onRim(a + 11.25f, z * SIDE), vec3(0.3f)), bulb);
        }
        for (int k = 0; k < 6; k++) {                                              // 6 diameters = 12 spokes
            glm::mat4 spoke = glm::rotate(wheel * glm::translate(glm::mat4(1.0f), vec3(0, 0, z * SIDE)), glm::radians(30.0f * k), vec3(0, 0, 1));
            r.draw(s.box, glm::scale(spoke, vec3(0.12f, 2 * RADIUS, 0.12f)), steel);
        }
    }

    // cabins. Each one is a CHILD of the wheel: it sits on the rim and turns with it...
    for (int k = 0; k < SEATS; k++) {
        glm::mat4 seat = wheel * glm::translate(glm::mat4(1.0f), onRim(360.0f * k / SEATS));
        // ...so we turn it back by the same angle, and then it hangs straight down
        seat = glm::rotate(seat, glm::radians(-angle), vec3(0, 0, 1));
        Material cabin; cabin.color = CABIN_COLOURS[k % 3];
        r.draw(s.box, seat * place(vec3(0), vec3(0.15f, 0.15f, 2 * SIDE)), steel);                 // the bar between the two rims
        r.draw(s.box, seat * place(vec3(0, -0.3f, 0), vec3(0.08f, 0.6f, 0.08f)), steel);          // hanger
        r.draw(s.box, seat * place(vec3(0, -0.65f, 0), vec3(1.5f, 0.1f, 1.9f)), rim);             // roof
        r.draw(s.box, seat * place(vec3(0, -1.15f, 0), vec3(1.3f, 0.9f, 1.7f)), cabin);           // body
        r.draw(s.box, seat * place(vec3(0, -1.05f, 0.87f), vec3(1.0f, 0.4f, 0.05f)), glass);      // windows (transparent)
        r.draw(s.box, seat * place(vec3(0, -1.05f, -0.87f), vec3(1.0f, 0.4f, 0.05f)), glass);
    }
}
