#include "scene/CoralReef.h"
#include <cmath>
#include <glm/gtc/constants.hpp>
#include "scene/Seabed.h"

using glm::vec3;

namespace {
// positions are offsets from the centre of the reef (x, z). The height comes from the seabed.
struct Cluster { float x, z; int tubes; float height; int colour; };
const Cluster CLUSTERS[] = {
    { -4.0f, -2.0f, 3, 2.6f, 0 }, { -1.5f, 3.0f, 3, 3.4f, 1 }, { 2.5f, -3.5f, 4, 2.2f, 2 },
    { 4.0f, 1.5f, 3, 3.0f, 0 },   { 0.0f, -0.5f, 4, 3.8f, 1 }, { -5.5f, 3.5f, 3, 2.0f, 2 },
};
struct Brain { float x, z, size; };
const Brain BRAINS[] = { { -2.5f, 0.5f, 1.8f }, { 1.0f, 3.5f, 1.4f }, { 1.8f, -2.0f, 1.2f }, { -4.0f, -4.5f, 1.5f } };
const vec3 COLOURS[] = { { 0.95f, 0.40f, 0.60f }, { 1.0f, 0.55f, 0.20f }, { 0.65f, 0.40f, 0.85f } };
const vec3 ARCH(6.0f, 0, 0);                    // the arch is on the park side of the reef, you walk through it along x
const float ARCH_SIZE = 6.0f;                   // diameter of the ring
}

CoralReef::CoralReef(ShapeLibrary& shapes, CollisionWorld& collision, vec3 position)
    : s(shapes), centre(position)
{
    for (const Cluster& c : CLUSTERS) {
        float x = centre.x + c.x, z = centre.z + c.z;
        collision.addBox(vec3(x, Seabed::height(x, z) + c.height / 2, z), vec3(1.3f, c.height, 1.3f));
    }
    for (const Brain& b : BRAINS) {
        float x = centre.x + b.x, z = centre.z + b.z;
        collision.addBox(vec3(x, Seabed::height(x, z) + b.size * 0.3f, z), vec3(b.size, b.size * 0.6f, b.size));
    }
    // the two feet of the arch (the ring itself is not solid: you fly through the hole)
    float ax = centre.x + ARCH.x, az = centre.z + ARCH.z, ground = Seabed::height(ax, az);
    collision.addBox(vec3(ax, ground + 0.9f, az - ARCH_SIZE / 2), vec3(0.9f, 1.8f, 0.9f));
    collision.addBox(vec3(ax, ground + 0.9f, az + ARCH_SIZE / 2), vec3(0.9f, 1.8f, 0.9f));
}

void CoralReef::draw(Renderer& r)
{
    for (const Cluster& c : CLUSTERS) {
        float x = centre.x + c.x, z = centre.z + c.z;
        float ground = Seabed::height(x, z) - 0.1f;
        Material coral; coral.color = COLOURS[c.colour]; coral.specular = glm::vec3(0.4f); coral.shininess = 32;
        for (int i = 0; i < c.tubes; i++) {
            // the tubes of a cluster stand in a small circle and have different heights
            float a = glm::two_pi<float>() * i / c.tubes;
            float height = c.height * (1.0f - 0.18f * i);
            // sway: the tube turns a little around its FOOT, so we turn first and place the tube above the foot
            float sway = 7.0f * std::sin(time * 1.2f + x * 0.7f + i * 0.9f);
            glm::mat4 foot = glm::rotate(place(vec3(x + 0.45f * std::cos(a), ground, z + 0.45f * std::sin(a)), vec3(1.0f)),
                                         glm::radians(sway), vec3(0, 0, 1));
            r.draw(s.cylinder, foot * place(vec3(0, height / 2, 0), vec3(0.38f, height, 0.38f)), coral);
            r.draw(s.sphere, foot * place(vec3(0, height, 0), vec3(0.52f)), coral);
        }
    }
    for (const Brain& b : BRAINS) {
        float x = centre.x + b.x, z = centre.z + b.z;
        Material brain; brain.color = { 0.85f, 0.65f, 0.55f }; brain.texture = s.stone; brain.uvScale = { 3, 3 };
        r.draw(s.sphere, place(vec3(x, Seabed::height(x, z) + b.size * 0.15f, z), vec3(b.size, b.size * 0.65f, b.size)), brain);
    }
    // arch: a torus turned to face x. Its lower half is under the sand.
    float ax = centre.x + ARCH.x, az = centre.z + ARCH.z;
    Material arch; arch.color = COLOURS[1]; arch.specular = glm::vec3(0.4f); arch.shininess = 32;
    r.draw(s.torus, place(vec3(ax, Seabed::height(ax, az) + 0.8f, az), vec3(ARCH_SIZE), 90.0f), arch);
}
