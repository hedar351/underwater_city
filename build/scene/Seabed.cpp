
#include "scene/Seabed.h"
#include <cmath>

#include "scene/Layout.h"
#include "scene/HarbourArea.h"
#include "scene/ParkArea.h"

using glm::vec3;

namespace {

// =========================================
// RESTAURANT AREA
// Distance from the restaurant on the ground
// =========================================

float awayFromRestaurant(float x, float z)
{
    return glm::length(
        glm::vec2(x, z) -
        glm::vec2(
            layout::RESTAURANT.x,
            layout::RESTAURANT.z
        )
    );
}

// Rocks and weeds must not grow inside
// the restaurant district.
bool inRestaurantZone(float x, float z)
{
    return awayFromRestaurant(x, z) <
           layout::RESTAURANT_FLAT + 3.0f;
}

}

// =========================================
// TERRAIN HEIGHT
// =========================================

float Seabed::height(float x, float z)
{
    // Dunes further away from the city
    float away = glm::smoothstep(
        20.0f,
        40.0f,
        std::sqrt(x * x + z * z)
    );

    // Keep harbour shore flat
    away *= harbour::duneFactor(x, z);

    // Keep fun park flat
    away *= park::duneFactor(x, z);

    // Keep restaurant area flat
    away *= glm::smoothstep(
        layout::RESTAURANT_FLAT,
        layout::RESTAURANT_FADE,
        awayFromRestaurant(x, z)
    );

    // Dune shape
    float dunes = away * (
        1.2f *
        std::sin(x * 0.17f) *
        std::cos(z * 0.13f) +
        0.6f
    );

    // Trench runs along z = -38
    float d = std::abs(
        z + 38.0f +
        3.0f * std::sin(x * 0.09f)
    );

    float trench = -16.0f * (
        1.0f - glm::smoothstep(3.0f, 8.0f, d)
    );

    return dunes + trench;
}

// =========================================
// CONSTRUCTOR
// =========================================

Seabed::Seabed(
    ShapeLibrary& shapes,
    CollisionWorld& collision
)
    : s(shapes),
      ground(Shape::terrain(120.0f, 200, &Seabed::height))
{
    collision.setGround(&Seabed::height);

    // =====================================
    // RANDOM GENERATOR FOR ROCKS
    // =====================================

    unsigned int seed = 7;

    auto random = [&seed](float lo, float hi) {
        seed = seed * 1103515245u + 12345u;

        return lo + (hi - lo) *
            ((seed >> 16) & 1023) / 1023.0f;
    };

    // =====================================
    // ROCKS
    // =====================================

    while (rocks.size() < 40)
    {
        float x = random(-55, 55);
        float z = random(-55, 55);

        // Keep rocks away from the central city
        if (x * x + z * z < 24 * 24)
            continue;

        // Generate all random rock properties
        // before checking excluded areas.
        vec3 size(
            random(1, 4),
            random(0.8f, 3),
            random(1, 4)
        );

        float turn = random(0, 360);

        // No rocks in harbour, park or restaurant
        if (
            harbour::contains(x, z, 2.0f) ||
            park::contains(x, z, 2.0f) ||
            inRestaurantZone(x, z)
        )
            continue;

        vec3 p(
            x,
            height(x, z) + size.y * 0.2f,
            z
        );

        rocks.push_back({ p, size, turn });

        collision.addBox(p, size * 0.8f);
    }

    // =====================================
    // RANDOM GENERATOR FOR WEEDS
    // Independent seed so adding/removing
    // rocks does not move the weeds.
    // =====================================

    seed = 99;

    // =====================================
    // WEEDS
    // =====================================

    while (weeds.size() < 70)
    {
        float x = random(-50, 50);
        float z = random(-30, 50);

        // Houses reach radius 19.4,
        // so no weeds closer than 21.
        if (x * x + z * z < 21 * 21)
            continue;

        float tall = random(1.5f, 3.5f);
        float turn = random(0, 6);

        // No weeds in harbour, park or restaurant
        if (
            harbour::contains(x, z, 1.0f) ||
            park::contains(x, z, 1.0f) ||
            inRestaurantZone(x, z)
        )
            continue;

        weeds.push_back({
            vec3(x, height(x, z), z),
            vec3(0.25f, tall, 0.25f),
            turn
        });
    }
}

// =========================================
// DRAW
// =========================================

void Seabed::draw(Renderer& r)
{
    // =====================================
    // SAND
    // =====================================

    Material sand;

    sand.color = { 0.90f, 0.78f, 0.52f };
    sand.texture = s.sand;
    sand.uvScale = { 40, 40 };
    sand.specular = glm::vec3(0.05f);

    r.draw(
        ground,
        glm::mat4(1.0f),
        sand
    );

    // =====================================
    // ROCKS
    // =====================================

    Material rock;

    rock.color = { 0.45f, 0.42f, 0.5f };
    rock.texture = s.stone;
    rock.uvScale = { 3, 2 };

    for (const Item& i : rocks)
    {
        r.draw(
            s.sphere,
            place(i.position, i.size, i.turn),
            rock
        );
    }

    // =====================================
    // WEEDS
    // =====================================

    Material leaf;

    leaf.color = { 0.2f, 0.65f, 0.3f };

    // Each plant is a chain of pieces.
    // The sway grows towards the top.
    for (const Item& i : weeds)
    {
        float piece = i.size.y / 5;

        for (int k = 0; k < 5; k++)
        {
            float sway =
                0.08f * k *
                std::sin(
                    time * 1.5f +
                    i.turn +
                    k * 0.5f
                );

            r.draw(
                s.sphere,
                place(
                    i.position +
                    vec3(
                        sway,
                        piece * (k + 0.5f),
                        0
                    ),
                    vec3(
                        i.size.x,
                        piece * 1.5f,
                        i.size.z
                    )
                ),
                leaf
            );
        }
    }
}

// #include "scene/Seabed.h"
// #include <cmath>
// #include "scene/HarbourArea.h"
// #include "scene/ParkArea.h"

// using glm::vec3;

// float Seabed::height(float x, float z)
// {
//     float away = glm::smoothstep(20.0f, 40.0f, std::sqrt(x * x + z * z));
//     away *= harbour::duneFactor(x, z);          // the harbour shore stays flat
//     away *= park::duneFactor(x, z);             // and so does the fun park
//     float dunes = away * (1.2f * std::sin(x * 0.17f) * std::cos(z * 0.13f) + 0.6f);
//     float d = std::abs(z + 38.0f + 3.0f * std::sin(x * 0.09f));
//     float trench = -16.0f * (1.0f - glm::smoothstep(3.0f, 8.0f, d));
//     return dunes + trench;
// }

// Seabed::Seabed(ShapeLibrary& shapes, CollisionWorld& collision)
//     : s(shapes), ground(Shape::terrain(120.0f, 200, &Seabed::height))
// {
//     collision.setGround(&Seabed::height);

//     unsigned int seed = 7;                      
//     auto random = [&seed](float lo, float hi) {
//         seed = seed * 1103515245u + 12345u;
//         return lo + (hi - lo) * ((seed >> 16) & 1023) / 1023.0f;
//     };
//     while (rocks.size() < 40) {
//         float x = random(-55, 55), z = random(-55, 55);
//         if (x * x + z * z < 24 * 24) continue;
//         vec3 size(random(1, 4), random(0.8f, 3), random(1, 4));
//         float turn = random(0, 360);
//         // the harbour is built here. This test comes AFTER all the random numbers of the rock are
//         // taken, so the next rocks get the same numbers as before and stay where they were.
//         if (harbour::contains(x, z, 2.0f) || park::contains(x, z, 2.0f)) continue;
//         vec3 p(x, height(x, z) + size.y * 0.2f, z);
//         rocks.push_back({ p, size, turn });
//         collision.addBox(p, size * 0.8f);
//     }
//     seed = 99;      // the weeds have their own numbers: adding or removing rocks no longer moves the weeds
//     while (weeds.size() < 70) {
//         float x = random(-50, 50), z = random(-30, 50);
//         if (x * x + z * z < 21 * 21) continue;      // the houses reach radius 19.4, so no weeds closer than 21
//         float tall = random(1.5f, 3.5f), turn = random(0, 6);
//         if (harbour::contains(x, z, 1.0f) || park::contains(x, z, 1.0f)) continue;        // no weeds on the harbour (same trick as the rocks)
//         weeds.push_back({ vec3(x, height(x, z), z), vec3(0.25f, tall, 0.25f), turn });
//     }
// }

// void Seabed::draw(Renderer& r)
// {
//     Material sand; sand.color = { 0.90f, 0.78f, 0.52f }; sand.texture = s.sand; sand.uvScale = { 40, 40 }; sand.specular = glm::vec3(0.05f);
//     r.draw(ground, glm::mat4(1.0f), sand);

//     Material rock; rock.color = { 0.45f, 0.42f, 0.5f }; rock.texture = s.stone; rock.uvScale = { 3, 2 };
//     for (const Item& i : rocks) r.draw(s.sphere, place(i.position, i.size, i.turn), rock);

//     Material leaf; leaf.color = { 0.2f, 0.65f, 0.3f };
//     for (const Item& i : weeds) {
//         float piece = i.size.y / 5;
//         for (int k = 0; k < 5; k++) {
//             float sway = 0.08f * k * std::sin(time * 1.5f + i.turn + k * 0.5f);
//             r.draw(s.sphere, place(i.position + vec3(sway, piece * (k + 0.5f), 0),
//                                    vec3(i.size.x, piece * 1.5f, i.size.z)), leaf);
//         }
//     }
// }
