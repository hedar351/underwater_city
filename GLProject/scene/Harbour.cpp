#include "scene/Harbour.h"
#include <cmath>
#include "scene/HarbourArea.h"
#include "scene/Seabed.h"

using glm::vec3;

namespace {
// Everything here is in LOCAL coordinates: the origin is the middle of the T head at sand level
// (so local y = world y), and +z points to the shore.
const float DECK_Y = harbour::DECK_Y, DECK_THICK = 0.2f;
const float DECK_BOTTOM = DECK_Y - DECK_THICK;
const float HEAD_WIDTH = 22.0f, HEAD_DEPTH = 6.0f, PIER_WIDTH = 4.0f;
const float SHORE = harbour::SHORE_Z - harbour::HEAD_Z;               // 12: the local z where the pier meets the sand
const float PIER_LENGTH = SHORE - HEAD_DEPTH / 2;                     // 9
const float PIER_MIDDLE = HEAD_DEPTH / 2 + PIER_LENGTH / 2;           // 7.5

// where the piles stand (x, z). Their height is NOT written here: it comes from the seabed.
const vec3 PILES[] = {
    { -10, 0, -2.5f }, { -5, 0, -2.5f }, { 0, 0, -2.5f }, { 5, 0, -2.5f }, { 10, 0, -2.5f },
    { -10, 0, 2.5f },  { -5, 0, 2.5f },  { 0, 0, 2.5f },  { 5, 0, 2.5f },  { 10, 0, 2.5f },
    { -1.7f, 0, 6 },   { 1.7f, 0, 6 },
};

// a straight railing on the deck, from one end to the other. Used for drawing AND collision.
struct Rail { float x0, z0, x1, z1; };
const Rail RAILS[] = {
    { -11, -3, 11, -3 },        // north side, over the abyss
    { -11, -3, -11, 3 },        // west end
    { 11, -3, 11, 3 },          // east end
    { -11, 3, -2, 3 },          // south side, left of the pier
    { 2, 3, 11, 3 },            // south side, right of the pier
    { -2, 3, -2, SHORE },       // pier, left side
    { 2, 3, 2, SHORE },         // pier, right side
};
float railLength(const Rail& r) { return std::hypot(r.x1 - r.x0, r.z1 - r.z0); }
float railTurn(const Rail& r) { return glm::degrees(std::atan2(r.x1 - r.x0, r.z1 - r.z0)); }   // yaw that points the box along the rail
vec3 railMiddle(const Rail& r) { return { (r.x0 + r.x1) / 2, 0, (r.z0 + r.z1) / 2 }; }

struct Crate { vec3 centre; float size, turn; };
const Crate CRATES[] = {
    { { -9.0f, DECK_Y + 0.5f, -1.6f }, 1.0f, 0 },
    { { -9.0f, DECK_Y + 1.5f, -1.6f }, 1.0f, 15 },       // stacked on the first one
    { { -7.6f, DECK_Y + 0.5f, -1.8f }, 1.0f, 20 },
    { { -8.5f, DECK_Y + 0.4f, 0.2f }, 0.8f, -10 },
};
struct Spot { float x, z; };
const Spot BARRELS[] = { { -9.0f, 1.9f }, { -7.9f, 2.0f } };
const Spot LAMPS[] = { { -10.0f, 2.4f }, { 10.0f, 2.4f } };
const float LAMP_HEIGHT = 2.4f;

// the crane: a mast on the deck and a boom that turns around its top
const vec3 MAST(8.0f, DECK_Y, 0.0f);
const float MAST_HEIGHT = 4.5f;

float groundUnder(const Pose& pose, const vec3& spot)
{
    vec3 w = pose.at(spot);
    return Seabed::height(w.x, w.z);
}
}

Harbour::Harbour(ShapeLibrary& shapes, CollisionWorld& collision)
    : s(shapes), pose{ vec3(harbour::PIER_X, 0.0f, harbour::HEAD_Z), 0.0f }
{
    // the two decks (solid, so you cannot fly through the planks)
    pose.addCollider(collision, vec3(0, DECK_Y - DECK_THICK / 2, 0), vec3(HEAD_WIDTH, DECK_THICK, HEAD_DEPTH));
    pose.addCollider(collision, vec3(0, DECK_Y - DECK_THICK / 2, PIER_MIDDLE), vec3(PIER_WIDTH, DECK_THICK, PIER_LENGTH));

    // a pile goes from the seabed up to the underside of the deck, so its length depends on the ground
    for (const vec3& spot : PILES) {
        float length = DECK_BOTTOM - groundUnder(pose, spot);
        pileLengths.push_back(length);
        pose.addCollider(collision, vec3(spot.x, DECK_BOTTOM - length / 2, spot.z), vec3(0.5f, length, 0.5f));
    }
    for (const Rail& r : RAILS)
        pose.addCollider(collision, railMiddle(r) + vec3(0, DECK_Y + 0.5f, 0), vec3(0.15f, 1.0f, railLength(r)), railTurn(r));
    pose.addCollider(collision, MAST + vec3(0, MAST_HEIGHT / 2, 0), vec3(0.8f, MAST_HEIGHT, 0.8f));
    for (const Crate& c : CRATES) pose.addCollider(collision, c.centre, vec3(c.size), c.turn);
    for (const Spot& b : BARRELS) pose.addCollider(collision, vec3(b.x, DECK_Y + 0.5f, b.z), vec3(0.7f, 1.0f, 0.7f));
    for (const Spot& l : LAMPS) pose.addCollider(collision, vec3(l.x, DECK_Y + LAMP_HEIGHT / 2, l.z), vec3(0.2f, LAMP_HEIGHT, 0.2f));
}

void Harbour::addLights(Renderer& r)
{
    for (const Spot& l : LAMPS)
        r.addLight({ pose.at(vec3(l.x, DECK_Y + LAMP_HEIGHT + 0.2f, l.z)), vec3(1.0f, 0.8f, 0.5f) });
}

void Harbour::draw(Renderer& r)
{
    Material deck;   deck.color = { 0.65f, 0.45f, 0.28f }; deck.texture = s.wood;
    Material beam;   beam.color = { 0.35f, 0.24f, 0.15f }; beam.texture = s.wood;
    Material rail;   rail.color = { 0.92f, 0.88f, 0.78f };
    Material steel;  steel.color = { 0.55f, 0.58f, 0.62f }; steel.specular = glm::vec3(0.7f); steel.shininess = 64;
    Material yellow; yellow.color = { 0.95f, 0.75f, 0.12f }; yellow.specular = glm::vec3(0.5f); yellow.shininess = 48;
    Material dark;   dark.color = { 0.12f, 0.12f, 0.14f };
    Material crate;  crate.color = { 0.72f, 0.52f, 0.30f }; crate.texture = s.wood;
    Material barrel; barrel.color = { 0.20f, 0.38f, 0.65f }; barrel.specular = glm::vec3(0.5f); barrel.shininess = 32;
    Material bulb;   bulb.color = { 1.0f, 0.9f, 0.6f }; bulb.emissive = 1.0f;

    // decks
    deck.uvScale = { 11, 3 };
    r.draw(s.box, pose.place(vec3(0, DECK_Y - DECK_THICK / 2, 0), vec3(HEAD_WIDTH, DECK_THICK, HEAD_DEPTH)), deck);
    deck.uvScale = { 2, 4.5f };
    r.draw(s.box, pose.place(vec3(0, DECK_Y - DECK_THICK / 2, PIER_MIDDLE), vec3(PIER_WIDTH, DECK_THICK, PIER_LENGTH)), deck);

    // two long beams under the head tie the piles together
    for (int side = -1; side <= 1; side += 2)
        r.draw(s.box, pose.place(vec3(0, DECK_BOTTOM - 0.15f, 2.5f * side), vec3(HEAD_WIDTH, 0.3f, 0.3f)), beam);

    // piles: the length was measured from the seabed in the constructor
    for (size_t i = 0; i < pileLengths.size(); i++) {
        float length = pileLengths[i];
        beam.uvScale = { 1, length / 2 };
        r.draw(s.cylinder, pose.place(vec3(PILES[i].x, DECK_BOTTOM - length / 2, PILES[i].z), vec3(0.5f, length, 0.5f)), beam);
    }

    // railings: a top bar, a lower bar and a post every 2 units
    for (const Rail& rl : RAILS) {
        float length = railLength(rl), turn = railTurn(rl);
        vec3 middle = railMiddle(rl);
        r.draw(s.box, pose.place(middle + vec3(0, DECK_Y + 0.95f, 0), vec3(0.1f, 0.1f, length), turn), rail);
        r.draw(s.box, pose.place(middle + vec3(0, DECK_Y + 0.5f, 0), vec3(0.06f, 0.06f, length), turn), rail);
        int posts = (int)std::ceil(length / 2.0f);
        for (int i = 0; i <= posts; i++) {
            float t = (float)i / posts;
            vec3 at(rl.x0 + (rl.x1 - rl.x0) * t, DECK_Y + 0.5f, rl.z0 + (rl.z1 - rl.z0) * t);
            r.draw(s.box, pose.place(at, vec3(0.12f, 1.0f, 0.12f)), rail);
        }
    }

    // crane. HIERARCHY: the boom turns around the mast, the cable hangs from the boom tip,
    // the hook hangs from the cable and the crate hangs from the hook. Each one is placed
    // relative to its parent, so when the parent moves all its children follow.
    r.draw(s.cylinder, pose.place(MAST + vec3(0, 0.3f, 0), vec3(1.4f, 0.6f, 1.4f)), steel);
    r.draw(s.box, pose.place(MAST + vec3(0, MAST_HEIGHT / 2, 0), vec3(0.6f, MAST_HEIGHT, 0.6f)), yellow);
    float swing = 60.0f * std::sin(time * 0.4f);                  // degrees, +60 to -60
    float cable = 2.2f + 0.8f * std::sin(time * 0.9f);            // the cable goes up and down
    glm::mat4 boom = pose.place(MAST + vec3(0, MAST_HEIGHT, 0), vec3(1.0f), swing);
    r.draw(s.box, boom * place(vec3(0, 0, 2.2f), vec3(0.35f, 0.35f, 5.4f)), yellow);        // the arm
    r.draw(s.box, boom * place(vec3(0, 0, -1.4f), vec3(0.9f, 0.7f, 0.9f)), steel);          // counterweight
    glm::mat4 tip = boom * place(vec3(0, 0, 4.6f), vec3(1.0f));
    r.draw(s.box, tip * place(vec3(0, -cable / 2, 0), vec3(0.05f, cable, 0.05f)), dark);    // cable
    r.draw(s.sphere, tip * place(vec3(0, -cable, 0), vec3(0.3f)), steel);                   // hook
    r.draw(s.box, tip * place(vec3(0, -cable - 0.55f, 0), vec3(0.9f)), crate);              // hanging crate

    // cargo at the west end
    for (const Crate& c : CRATES) r.draw(s.box, pose.place(c.centre, vec3(c.size), c.turn), crate);
    for (const Spot& b : BARRELS) {
        r.draw(s.cylinder, pose.place(vec3(b.x, DECK_Y + 0.5f, b.z), vec3(0.7f, 1.0f, 0.7f)), barrel);
        r.draw(s.cylinder, pose.place(vec3(b.x, DECK_Y + 0.3f, b.z), vec3(0.74f, 0.08f, 0.74f)), dark);
        r.draw(s.cylinder, pose.place(vec3(b.x, DECK_Y + 0.7f, b.z), vec3(0.74f, 0.08f, 0.74f)), dark);
    }

    // lamp posts (the lights themselves are added in addLights)
    for (const Spot& l : LAMPS) {
        r.draw(s.cylinder, pose.place(vec3(l.x, DECK_Y + LAMP_HEIGHT / 2, l.z), vec3(0.12f, LAMP_HEIGHT, 0.12f)), dark);
        r.draw(s.sphere, pose.place(vec3(l.x, DECK_Y + LAMP_HEIGHT + 0.2f, l.z), vec3(0.45f)), bulb);
    }
}
