#include "scene/Carousel.h"
#include <cmath>

using glm::vec3;

namespace {
const float BASE_RADIUS = 4.4f, PLATFORM_Y = 0.5f;       // the base is 0.5 high, the turning platform sits on it
const float HORSE_RADIUS = 2.8f, CANOPY_Y = 4.6f;
const int HORSES = 6;
const float SPEED = 25.0f;                               // degrees per second
}

Carousel::Carousel(ShapeLibrary& shapes, CollisionWorld& collision, vec3 position, float yaw)
    : s(shapes), pose{ position, yaw }
{
    pose.addCollider(collision, vec3(0, 0.25f, 0), vec3(6.0f, 0.5f, 6.0f));       // the base: a square that fits inside the circle
    pose.addCollider(collision, vec3(0, 2.5f, 0), vec3(0.8f, 5.0f, 0.8f));        // the pole in the middle
}

void Carousel::update(float dt, const Input&, const vec3&)
{
    time += dt;
    angle += SPEED * dt;
}

void Carousel::draw(Renderer& r)
{
    Material stone; stone.color = { 0.75f, 0.70f, 0.65f }; stone.texture = s.stone;
    Material floor; floor.color = { 0.85f, 0.60f, 0.35f }; floor.texture = s.wood; floor.uvScale = { 2, 2 };
    Material brass; brass.color = { 0.90f, 0.70f, 0.25f }; brass.specular = glm::vec3(0.8f); brass.shininess = 64;
    Material red;   red.color = { 0.85f, 0.20f, 0.25f };
    Material cream; cream.color = { 0.95f, 0.90f, 0.78f };
    Material saddle; saddle.color = { 0.80f, 0.15f, 0.20f };
    const vec3 COATS[] = { { 0.95f, 0.95f, 0.92f }, { 0.55f, 0.35f, 0.20f }, { 0.25f, 0.25f, 0.30f } };

    // the base does not move
    r.draw(s.cylinder, pose.place(vec3(0, 0.25f, 0), vec3(2 * BASE_RADIUS, 0.5f, 2 * BASE_RADIUS)), stone);

    // HIERARCHY: 'spin' is the parent. The platform, the middle pole and every horse are drawn
    // as  spin * (their own place), so when the angle grows they all go round together.
    glm::mat4 spin = pose.place(vec3(0, PLATFORM_Y, 0), vec3(1.0f), angle);
    r.draw(s.cylinder, spin * place(vec3(0, 0.05f, 0), vec3(8.0f, 0.1f, 8.0f)), floor);
    r.draw(s.cylinder, spin * place(vec3(0, 2.1f, 0), vec3(0.5f, 4.2f, 0.5f)), brass);

    for (int k = 0; k < HORSES; k++) {
        float a = glm::radians(360.0f * k / HORSES);
        vec3 p(HORSE_RADIUS * std::cos(a), 0, HORSE_RADIUS * std::sin(a));
        // the horse looks along its way: the platform moves a point in the direction (sin a, -cos a)
        float look = 180.0f - 360.0f * k / HORSES;
        glm::mat4 horse = spin * place(p, vec3(1.0f), look);
        // each horse goes up and down, but at a different moment (the k in the sine)
        float bob = 0.9f + 0.35f * std::sin(time * 2.5f + k * 1.05f);
        Material coat; coat.color = COATS[k % 3];

        r.draw(s.cylinder, horse * place(vec3(0, 1.85f, 0), vec3(0.08f, 3.7f, 0.08f)), brass);         // pole
        r.draw(s.box, horse * place(vec3(0, bob, 0), vec3(0.5f, 0.55f, 1.1f)), coat);                     // body
        r.draw(s.box, horse * place(vec3(0, bob + 0.32f, 0), vec3(0.55f, 0.1f, 0.5f)), saddle);           // saddle
        r.draw(s.box, horse * place(vec3(0, bob + 0.45f, 0.6f), vec3(0.3f, 0.45f, 0.5f)), coat);          // head
        r.draw(s.box, horse * place(vec3(0, bob - 0.1f, -0.62f), vec3(0.1f, 0.5f, 0.1f)), coat);          // tail
        r.draw(s.box, horse * place(vec3(0.15f, bob - 0.5f, 0.4f), vec3(0.12f, 0.45f, 0.12f)), coat);     // legs
        r.draw(s.box, horse * place(vec3(-0.15f, bob - 0.5f, 0.4f), vec3(0.12f, 0.45f, 0.12f)), coat);
        r.draw(s.box, horse * place(vec3(0.15f, bob - 0.5f, -0.4f), vec3(0.12f, 0.45f, 0.12f)), coat);
        r.draw(s.box, horse * place(vec3(-0.15f, bob - 0.5f, -0.4f), vec3(0.12f, 0.45f, 0.12f)), coat);
    }

    // the roof does not move: a ring, a cone, a ball on top, and bulbs that blink in turn
    r.draw(s.cylinder, pose.place(vec3(0, CANOPY_Y - 0.15f, 0), vec3(9.4f, 0.3f, 9.4f)), red);
    r.draw(s.cone, pose.place(vec3(0, CANOPY_Y + 0.9f, 0), vec3(9.8f, 1.8f, 9.8f)), cream);
    r.draw(s.sphere, pose.place(vec3(0, CANOPY_Y + 1.95f, 0), vec3(0.5f)), brass);
    for (int i = 0; i < 12; i++) {
        float a = glm::radians(30.0f * i);
        Material bulb; bulb.color = { 1.0f, 0.9f, 0.55f };
        bulb.emissive = ((int)(time * 3.0f) + i) % 2 ? 1.0f : 0.2f;
        r.draw(s.sphere, pose.place(vec3(4.7f * std::cos(a), CANOPY_Y - 0.45f, 4.7f * std::sin(a)), vec3(0.28f)), bulb);
    }
}
