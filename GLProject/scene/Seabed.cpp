#include "scene/Seabed.h"
#include <cmath>

using glm::vec3;

float Seabed::height(float x, float z)
{
    float away = glm::smoothstep(20.0f, 40.0f, std::sqrt(x * x + z * z));
    float dunes = away * (1.2f * std::sin(x * 0.17f) * std::cos(z * 0.13f) + 0.6f);
    float d = std::abs(z + 38.0f + 3.0f * std::sin(x * 0.09f));
    float trench = -16.0f * (1.0f - glm::smoothstep(3.0f, 8.0f, d));
    return dunes + trench;
}

Seabed::Seabed(ShapeLibrary& shapes, CollisionWorld& collision)
    : s(shapes), ground(Shape::terrain(120.0f, 200, &Seabed::height))
{
    collision.setGround(&Seabed::height);

    unsigned int seed = 7;                      
    auto random = [&seed](float lo, float hi) {
        seed = seed * 1103515245u + 12345u;
        return lo + (hi - lo) * ((seed >> 16) & 1023) / 1023.0f;
    };
    while (rocks.size() < 40) {
        float x = random(-55, 55), z = random(-55, 55);
        if (x * x + z * z < 24 * 24) continue;
        vec3 size(random(1, 4), random(0.8f, 3), random(1, 4));
        vec3 p(x, height(x, z) + size.y * 0.2f, z);
        rocks.push_back({ p, size, random(0, 360) });
        collision.addBox(p, size * 0.8f);
    }
    while (weeds.size() < 70) {
        float x = random(-50, 50), z = random(-30, 50);
        if (x * x + z * z < 18 * 18) continue;
        weeds.push_back({ vec3(x, height(x, z), z), vec3(0.25f, random(1.5f, 3.5f), 0.25f), random(0, 6) });
    }
}

void Seabed::draw(Renderer& r)
{
    Material sand; sand.color = { 0.90f, 0.78f, 0.52f }; sand.texture = s.sand; sand.uvScale = { 40, 40 }; sand.specular = glm::vec3(0.05f);
    r.draw(ground, glm::mat4(1.0f), sand);

    Material rock; rock.color = { 0.45f, 0.42f, 0.5f }; rock.texture = s.stone; rock.uvScale = { 3, 2 };
    for (const Item& i : rocks) r.draw(s.sphere, place(i.position, i.size, i.turn), rock);

    Material leaf; leaf.color = { 0.2f, 0.65f, 0.3f };
    for (const Item& i : weeds) {
        float piece = i.size.y / 5;
        for (int k = 0; k < 5; k++) {
            float sway = 0.08f * k * std::sin(time * 1.5f + i.turn + k * 0.5f);
            r.draw(s.sphere, place(i.position + vec3(sway, piece * (k + 0.5f), 0),
                                   vec3(i.size.x, piece * 1.5f, i.size.z)), leaf);
        }
    }
}
