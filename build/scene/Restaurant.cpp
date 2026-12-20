#include "scene/Restaurant.h"
#include <algorithm>
#include <cmath>
#include <glm/gtc/constants.hpp>

using glm::vec2;
using glm::vec3;

namespace {
const float HALF_W = 8.0f;            
const float HALF_D = 6.0f;           
const float WALL_H = 3.2f;
const float RIDGE = 2.6f;           
const float THICK = 0.3f;
const float DOOR_HALF = 1.2f, DOOR_H = 2.6f;    
const float WIN_Y0 = 1.0f, WIN_Y1 = 2.4f;
const float PLAZA_END = 13.8f;     


struct Opening { float from, to, y0, y1; };

float ceilingAt(float z) { return WALL_H + RIDGE * (1.0f - std::fabs(z) / HALF_D); }

struct TableSpec { vec2 at; int chairs; float firstAngle; bool outdoor; };
const TableSpec TABLES[] = {
    { { -4.8f,  3.4f }, 4,  0.0f, false },
    { { -4.8f,  0.4f }, 4,  0.0f, false },
    { {  4.8f,  0.6f }, 4, 45.0f, false },
    { {  4.8f, -3.3f }, 4, 45.0f, false },
    { { -4.5f,  9.6f }, 3,  0.0f, true },      
    { {  4.5f,  9.6f }, 4, 45.0f, true },
};
const int TABLE_COUNT = sizeof(TABLES) / sizeof(TABLES[0]);
const float CHAIR_R = 0.95f;                   

vec3 chairAt(const TableSpec& t, int i)
{
    float a = glm::radians(t.firstAngle + 360.0f * i / t.chairs);
    return vec3(t.at.x + CHAIR_R * std::sin(a), 0.0f, t.at.y + CHAIR_R * std::cos(a));
}

const vec2 LAMPS[] = { { -4.8f, 3.4f }, { -4.8f, 0.4f }, { 4.8f, 0.6f }, { 4.8f, -3.3f }, { -4.5f, -3.6f } };
const vec3 LIGHTS[] = { { -4.8f, 2.5f, 1.9f }, { 4.8f, 2.5f, -1.3f }, { -4.5f, 2.4f, -3.6f } };
}

Restaurant::Restaurant(ShapeLibrary& shapes, CollisionWorld& col, vec3 position, float yaw)
    : s(shapes), collision(col), pose{ position, yaw }
{
    auto shiny = [](Material& m, float spec, float power) { m.specular = glm::vec3(spec); m.shininess = power; };
    look.wall.color = { 1.0f, 0.92f, 0.72f };       look.wall.texture = s.stone;      look.wall.uvScale = { 3, 1 };
    look.floorWood.color = { 0.78f, 0.57f, 0.36f }; look.floorWood.texture = s.wood;  look.floorWood.uvScale = { 8, 6 };
    look.tile.color = { 0.80f, 0.93f, 0.96f };      look.tile.texture = s.stone;      look.tile.uvScale = { 6, 4 };   shiny(look.tile, 0.5f, 48);
    look.plaza.color = { 0.78f, 0.80f, 0.82f };     look.plaza.texture = s.stone;     look.plaza.uvScale = { 8, 10 };
    look.roof.color = { 0.18f, 0.62f, 0.64f };      shiny(look.roof, 0.5f, 32);
    look.trim.color = { 0.98f, 0.93f, 0.83f };
    look.wood.color = { 0.55f, 0.33f, 0.18f };      look.wood.texture = s.wood;
    look.lightWood.color = { 0.88f, 0.68f, 0.42f }; look.lightWood.texture = s.wood;
    look.steel.color = { 0.72f, 0.75f, 0.78f };     shiny(look.steel, 0.9f, 64);
    look.dark.color = { 0.12f, 0.12f, 0.14f };      shiny(look.dark, 0.3f, 24);
    look.white.color = { 0.96f, 0.96f, 0.96f };     shiny(look.white, 0.7f, 64);
    look.gold.color = { 0.95f, 0.75f, 0.20f };      shiny(look.gold, 0.9f, 64);
    look.cloth[0].color = { 0.90f, 0.30f, 0.30f };  look.cloth[1].color = { 0.25f, 0.55f, 0.85f };
    look.cushion[0].color = { 0.90f, 0.55f, 0.20f }; look.cushion[1].color = { 0.30f, 0.70f, 0.60f };
    look.curtain.color = { 0.85f, 0.35f, 0.45f };
    look.glass.color = { 0.6f, 0.85f, 1.0f };       look.glass.alpha = 0.25f;  shiny(look.glass, 1.0f, 96);
    look.water.color = { 0.5f, 0.85f, 1.0f };       look.water.alpha = 0.22f;  shiny(look.water, 1.0f, 96);
    look.jar.color = { 0.8f, 0.95f, 0.9f };         look.jar.alpha = 0.40f;    shiny(look.jar, 1.0f, 96);
    look.steam.color = { 1.0f, 1.0f, 1.0f };        look.steam.alpha = 0.5f;   shiny(look.steam, 0.0f, 8);
    look.red.color = { 0.85f, 0.20f, 0.20f };
    look.green.color = { 0.30f, 0.70f, 0.30f };
    look.orange.color = { 0.95f, 0.55f, 0.15f };
    look.tan.color = { 0.90f, 0.75f, 0.50f };
    look.board.color = { 0.12f, 0.30f, 0.25f };
    look.mint.color = { 0.72f, 0.90f, 0.86f };      shiny(look.mint, 0.7f, 64);

    // ---------- walls: cut into boxes around the door and the windows ----------
    auto wall = [&](bool alongX, float fixed, float from, float to, std::vector<Opening> holes) {
        std::sort(holes.begin(), holes.end(), [](const Opening& a, const Opening& b) { return a.from < b.from; });
        auto add = [&](std::vector<Box>& list, float a0, float a1, float y0, float y1, float thick) {
            float along = (a0 + a1) / 2, length = a1 - a0, y = (y0 + y1) / 2, h = y1 - y0;
            if (alongX) list.push_back({ vec3(along, y, fixed), vec3(length, h, thick) });
            else        list.push_back({ vec3(fixed, y, along), vec3(thick, h, length) });
        };
        float cursor = from;
        for (const Opening& o : holes) {
            if (o.from > cursor) add(walls, cursor, o.from, 0, WALL_H, THICK);          // solid part before the hole
            if (o.y0 > 0) {                                                               // a window: wall below + glass
                add(walls, o.from, o.to, 0, o.y0, THICK);
                add(glass, o.from, o.to, o.y0, o.y1, 0.06f);
            }
            if (o.y1 < WALL_H) add(walls, o.from, o.to, o.y1, WALL_H, THICK);           // wall above (a door gets its lintel here)
            cursor = o.to;
        }
        if (cursor < to) add(walls, cursor, to, 0, WALL_H, THICK);
    };
    const float EDGE = HALF_W + THICK / 2;                  // front/back walls also cover the corners
    wall(true, HALF_D, -EDGE, EDGE, { { -DOOR_HALF, DOOR_HALF, 0, DOOR_H },        // double door
                                      { -6.5f, -2.5f, WIN_Y0, WIN_Y1 },
                                      { 2.5f, 6.5f, WIN_Y0, WIN_Y1 } });
    wall(true, -HALF_D, -EDGE, EDGE, {});                                           // back wall
    wall(false, -HALF_W, -HALF_D, HALF_D, { { -3.8f, -2.4f, WIN_Y0 + 0.2f, WIN_Y1 } });   // left wall: kitchen window
    wall(false, HALF_W, -HALF_D, HALF_D, { { -2.0f, 3.0f, WIN_Y0, WIN_Y1 } });             // right wall: big window

    // ---------- collision ----------
    for (const Box& b : walls) pose.addCollider(collision, b.centre, b.size);
    for (const Box& b : glass) pose.addCollider(collision, b.centre, b.size);
    doorCollider = pose.addCollider(collision, vec3(0, DOOR_H / 2, HALF_D), vec3(2 * DOOR_HALF, DOOR_H, THICK));

    auto solid = [&](vec3 centre, vec3 size) { pose.addCollider(collision, centre, size); };
    // kitchen
    solid(vec3(-7.1f, 1.1f, -5.2f), vec3(1.3f, 2.2f, 1.2f));          // fridge
    solid(vec3(-5.0f, 1.4f, -5.3f), vec3(2.2f, 2.8f, 1.0f));          // stove + hood
    solid(vec3(-2.7f, 0.45f, -5.3f), vec3(1.6f, 0.9f, 1.0f));         // sink
    solid(vec3(-4.6f, 0.45f, -3.3f), vec3(2.5f, 0.9f, 1.0f));         // prep table
    solid(vec3(-4.925f, 0.55f, -1.6f), vec3(5.85f, 1.1f, 0.8f));      // pass counter
    solid(vec3(-1.3f, 0.35f, -5.4f), vec3(0.45f, 0.7f, 0.45f));       // bin
    // cashier and aquarium
    solid(vec3(4.2f, 0.55f, 4.6f), vec3(3.2f, 1.1f, 1.0f));           // cashier counter
    solid(vec3(3.9f, 0.4f, 5.4f), vec3(0.45f, 0.8f, 0.45f));          // stool
    solid(vec3(3.2f, 1.1f, -5.2f), vec3(3.0f, 2.2f, 1.0f));           // aquarium
    // plaza
    solid(vec3(7.2f, 2.3f, 12.0f), vec3(0.25f, 4.6f, 0.25f));         // sign pole
    for (float x : { -8.0f, 8.0f }) solid(vec3(x, 1.5f, 13.3f), vec3(0.25f, 3.0f, 0.25f));     // lamp posts
    for (float x : { -3.2f, 3.2f }) solid(vec3(x, 0.7f, 13.2f), vec3(1.2f, 1.4f, 0.6f));       // planters
    // tables and chairs (a round table is approximated by a box)
    for (const TableSpec& t : TABLES) {
        vec3 centre(t.at.x, 0, t.at.y);
        solid(centre + vec3(0, 0.475f, 0), vec3(1.3f, 0.95f, 1.3f));
        for (int c = 0; c < t.chairs; c++) {
            vec3 p = chairAt(t, c);
            pose.addCollider(collision, p + vec3(0, 0.55f, 0), vec3(0.55f, 1.1f, 0.55f), facing(p, centre));
        }
    }
}

// ================= update =================

void Restaurant::update(float dt, const Input& in, const vec3& user)
{
    time += dt;
    bool inside = glm::length(user - pose.at(vec3(0, 1.5f, 0))) < HALF_W + 2.0f;
    bool atDoor = glm::length(user - pose.at(vec3(0, 1.5f, HALF_D))) < 5.0f;
    if (atDoor && in.interact) doorOpen = !doorOpen;
    if (inside && in.lamp) lampsOn = !lampsOn;
    if (inside && in.curtain) curtainClosed = !curtainClosed;

    // animate towards the wanted state
    float wantedDoor = doorOpen ? 100.0f : 0.0f, wantedCurtain = curtainClosed ? 1.0f : 0.25f;
    doorAngle += glm::clamp(wantedDoor - doorAngle, -120.0f * dt, 120.0f * dt);
    curtain += glm::clamp(wantedCurtain - curtain, -1.0f * dt, 1.0f * dt);
    collision.setEnabled(doorCollider, doorAngle < 60.0f);
}

void Restaurant::addLights(Renderer& r)
{
    if (!lampsOn) return;
    for (const vec3& l : LIGHTS) r.addLight({ pose.at(l), vec3(1.0f, 0.85f, 0.60f) });
}

// ================= small helpers =================

void Restaurant::box(Renderer& r, vec3 c, vec3 size, const Material& m, float yaw)      { r.draw(s.box, pose.place(c, size, yaw), m); }
void Restaurant::cylinder(Renderer& r, vec3 c, vec3 size, const Material& m)           { r.draw(s.cylinder, pose.place(c, size), m); }
void Restaurant::sphere(Renderer& r, vec3 c, vec3 size, const Material& m)             { r.draw(s.sphere, pose.place(c, size), m); }

// A cartoon fish. 'base' puts it somewhere and turns it; it looks towards +X. k = length.
void Restaurant::drawFish(Renderer& r, const glm::mat4& base, float k, float wiggle, const Material& body, const Material& fin)
{
    r.draw(s.sphere, base * place(vec3(0), k * vec3(1.0f, 0.55f, 0.3f)), body);
    r.draw(s.sphere, base * place(vec3(0.05f * k, 0.3f * k, 0), k * vec3(0.45f, 0.3f, 0.05f)), fin);   // back fin
    // tail: a flat cone. Turned so that its point touches the body and the wide side swings behind.
    glm::mat4 t = glm::translate(base, vec3(-0.45f * k, 0, 0));
    t = glm::rotate(t, glm::radians(wiggle), vec3(0, 1, 0));
    t = glm::rotate(t, glm::radians(-90.0f), vec3(0, 0, 1));
    r.draw(s.cone, glm::scale(t, k * vec3(0.5f, 0.4f, 0.08f)), fin);
    for (float side = -1.0f; side <= 1.0f; side += 2.0f) {                                              // two eyes
        r.draw(s.sphere, base * place(vec3(0.30f * k, 0.08f * k, side * 0.12f * k), vec3(0.16f * k)), look.white);
        r.draw(s.sphere, base * place(vec3(0.33f * k, 0.08f * k, side * 0.15f * k), vec3(0.08f * k)), look.dark);
    }
}

// The chair faces +Z of its own. 'yaw' turns it, so it looks at the table.
void Restaurant::drawChair(Renderer& r, vec3 at, float yaw, const Material& cushion)
{
    glm::mat4 base = pose.place(at, vec3(1.0f), yaw);
    auto part = [&](vec3 c, vec3 size, const Material& m) { r.draw(s.box, base * place(c, size), m); };
    part(vec3(0, 0.50f, 0), vec3(0.50f, 0.07f, 0.50f), look.wood);              // seat
    part(vec3(0, 0.55f, 0), vec3(0.44f, 0.06f, 0.44f), cushion);                // soft pad
    for (float x : { -0.2f, 0.2f })
        for (float z : { -0.2f, 0.2f }) part(vec3(x, 0.25f, z), vec3(0.06f, 0.5f, 0.06f), look.wood);   // 4 legs
    part(vec3(0, 0.88f, -0.22f), vec3(0.50f, 0.55f, 0.06f), look.wood);         // back rest
}

void Restaurant::drawTable(Renderer& r, vec3 at, const Material& cloth, bool parasol)
{
    cylinder(r, at + vec3(0, 0.03f, 0), vec3(0.75f, 0.06f, 0.75f), look.dark);          // foot
    cylinder(r, at + vec3(0, 0.45f, 0), vec3(0.12f, 0.80f, 0.12f), look.dark);          // stem
    cylinder(r, at + vec3(0, 0.89f, 0), vec3(1.30f, 0.07f, 1.30f), cloth);              // top with a table cloth (0.855..0.925)

    // four plates, each with some food
    Material food[4] = { look.orange, look.green, look.red, look.tan };
    for (int i = 0; i < 4; i++) {
        float a = glm::half_pi<float>() * i + 0.5f;
        vec3 p = at + vec3(0.4f * std::sin(a), 0, 0.4f * std::cos(a));
        cylinder(r, p + vec3(0, 0.935f, 0), vec3(0.34f, 0.02f, 0.34f), look.white);
        sphere(r, p + vec3(0, 0.985f, 0), vec3(0.16f, 0.10f, 0.16f), food[i]);
    }

    if (parasol) {
        cylinder(r, at + vec3(0, 1.6f, 0), vec3(0.06f, 1.4f, 0.06f), look.trim);                     // pole
        r.draw(s.cone, pose.place(at + vec3(0, 2.55f, 0), vec3(2.8f, 0.7f, 2.8f)), cloth);          // canopy
        sphere(r, at + vec3(0, 2.93f, 0), vec3(0.14f), look.trim);
    } else {
        cylinder(r, at + vec3(0, 1.10f, 0), vec3(0.03f, 0.3f, 0.03f), look.green);                   // flower in a glass vase
        sphere(r, at + vec3(0, 1.28f, 0), vec3(0.2f), look.orange);
        cylinder(r, at + vec3(0, 1.05f, 0), vec3(0.13f, 0.25f, 0.13f), look.jar);
    }
}

void Restaurant::drawTables(Renderer& r, bool outdoor)
{
    for (int i = 0; i < TABLE_COUNT; i++) {
        const TableSpec& t = TABLES[i];
        if (t.outdoor != outdoor) continue;
        vec3 centre(t.at.x, 0, t.at.y);
        drawTable(r, centre, look.cloth[i % 2], outdoor);
        for (int c = 0; c < t.chairs; c++) {
            vec3 p = chairAt(t, c);
            drawChair(r, p, facing(p, centre), look.cushion[i % 2]);
        }
    }
}

void Restaurant::drawLamp(Renderer& r, float x, float z)
{
    float top = ceilingAt(z) - 0.05f, bottom = 3.0f;
    cylinder(r, vec3(x, (top + bottom) / 2, z), vec3(0.03f, top - bottom, 0.03f), look.dark);       // cord
    r.draw(s.cone, pose.place(vec3(x, 2.9f, z), vec3(0.9f, 0.4f, 0.9f)), look.cloth[0]);            // shade
    Material bulb;
    bulb.color = lampsOn ? vec3(1.0f, 0.9f, 0.6f) : vec3(0.35f);
    bulb.emissive = lampsOn ? 1.0f : 0.0f;
    sphere(r, vec3(x, 2.72f, z), vec3(0.22f), bulb);
}

// ================= the building =================

void Restaurant::drawShell(Renderer& r)
{
    // floors: paving under everything, wood in the dining room, tiles in the kitchen
    box(r, vec3(0, 0.03f, (PLAZA_END - 6.5f) / 2), vec3(17.0f, 0.06f, PLAZA_END + 6.5f), look.plaza);
    box(r, vec3(0, 0.07f, 0), vec3(15.7f, 0.02f, 11.7f), look.floorWood);
    box(r, vec3(-4.225f, 0.085f, -3.925f), vec3(7.25f, 0.01f, 3.85f), look.tile);
    box(r, vec3(0, 0.07f, 6.8f), vec3(2.2f, 0.02f, 0.9f), look.red);                              // door mat

    // walls and windows
    for (const Box& b : walls) box(r, b.centre, b.size, look.wall);
    for (const Box& b : glass) box(r, b.centre, b.size, look.glass);
    for (float x : { -HALF_W, HALF_W })
        for (float z : { -HALF_D, HALF_D }) box(r, vec3(x, 1.7f, z), vec3(0.55f, WALL_H + 0.1f, 0.55f), look.trim);   // corner posts

    // curtains of the two front windows: two panels each, they slide to the middle when closed
    const float windows[2][2] = { { -6.5f, -2.5f }, { 2.5f, 6.5f } };
    for (const auto& w : windows) {
        float width = 2.0f * curtain;
        box(r, vec3(w[0] + width / 2, 1.7f, HALF_D - 0.23f), vec3(width, 1.6f, 0.05f), look.curtain);
        box(r, vec3(w[1] - width / 2, 1.7f, HALF_D - 0.23f), vec3(width, 1.6f, 0.05f), look.curtain);
        box(r, vec3((w[0] + w[1]) / 2, 2.55f, HALF_D - 0.23f), vec3(4.4f, 0.05f, 0.05f), look.dark);   // rod
    }

    // roof: two slabs that lean on each other like a tent
    float tilt = glm::degrees(std::atan(RIDGE / HALF_D));
    float run = HALF_D + 0.6f;                                    // 0.6 hangs over the wall
    float length = run * std::sqrt(1.0f + (RIDGE / HALF_D) * (RIDGE / HALF_D));
    for (int side = -1; side <= 1; side += 2) {                   // -1 back slope, +1 front slope
        glm::mat4 m = pose.place(vec3(0, ceilingAt(side * run / 2), side * run / 2), vec3(1.0f));
        m = glm::rotate(m, glm::radians(side * tilt), vec3(1, 0, 0));
        r.draw(s.box, glm::scale(m, vec3(2 * HALF_W + 1.0f, 0.25f, length + 0.1f)), look.roof);
    }
    box(r, vec3(0, WALL_H + RIDGE + 0.1f, 0), vec3(2 * HALF_W + 1.0f, 0.3f, 0.6f), look.trim);   // ridge cap

    // the two end walls above the side walls: steps that get narrower (a "crow-stepped" gable)
    const int STEPS = 8;
    float step = RIDGE / STEPS;
    for (float side : { -1.0f, 1.0f })
        for (int k = 0; k < STEPS; k++)
            box(r, vec3(side * HALF_W, WALL_H + step * (k + 0.5f), 0), vec3(THICK, step, 2 * HALF_D * (1.0f - k / (float)STEPS)), look.wall);

    // the double door: each leaf turns around its outer edge and opens inwards
    for (int leaf = 0; leaf < 2; leaf++) {
        float dir = leaf == 0 ? 1.0f : -1.0f;                     // +1 left leaf, -1 right leaf
        glm::mat4 hinge = pose.place(vec3(-dir * DOOR_HALF, 0, HALF_D), vec3(1.0f), dir * doorAngle);
        r.draw(s.box, hinge * place(vec3(dir * 0.6f, 1.3f, 0), vec3(1.2f, 2.6f, 0.1f)), look.wood);
        r.draw(s.box, hinge * place(vec3(dir * 0.6f, 1.7f, 0), vec3(0.7f, 0.8f, 0.12f)), look.glass);   // small glass window
        r.draw(s.sphere, hinge * place(vec3(dir * 1.05f, 1.2f, 0.1f), vec3(0.1f)), look.gold);          // handle
    }

    // inside, left wall: a life ring (torus turned to lie flat on the wall) and the menu board on the right wall
    r.draw(s.torus, pose.place(vec3(-HALF_W + 0.2f, 2.2f, 2.8f), vec3(0.9f), 90.0f), look.red);
}

void Restaurant::drawKitchen(Renderer& r)
{
    // fridge, two doors, two handles
    box(r, vec3(-7.1f, 1.1f, -5.2f), vec3(1.3f, 2.2f, 1.2f), look.mint);
    box(r, vec3(-7.1f, 1.45f, -4.58f), vec3(1.3f, 0.04f, 0.04f), look.dark);
    box(r, vec3(-6.7f, 1.9f, -4.56f), vec3(0.05f, 0.5f, 0.05f), look.steel);
    box(r, vec3(-6.7f, 1.0f, -4.56f), vec3(0.05f, 0.5f, 0.05f), look.steel);

    // stove: body, dark top, 4 burners (the two at the back glow), oven door, handle and knobs
    box(r, vec3(-5.0f, 0.45f, -5.3f), vec3(2.2f, 0.9f, 1.0f), look.steel);
    box(r, vec3(-5.0f, 0.92f, -5.3f), vec3(2.2f, 0.04f, 1.0f), look.dark);
    Material fire = look.orange; fire.emissive = 1.0f;
    const vec2 burners[4] = { { -5.5f, -5.55f }, { -4.5f, -5.55f }, { -5.5f, -5.05f }, { -4.5f, -5.05f } };
    for (int i = 0; i < 4; i++)
        cylinder(r, vec3(burners[i].x, 0.955f, burners[i].y), vec3(0.5f, 0.03f, 0.5f), i < 2 ? fire : look.steel);
    box(r, vec3(-5.0f, 0.42f, -4.78f), vec3(1.8f, 0.5f, 0.04f), look.dark);
    box(r, vec3(-5.0f, 0.72f, -4.75f), vec3(1.4f, 0.04f, 0.06f), look.steel);
    for (float x : { -5.6f, -5.2f, -4.8f, -4.4f }) sphere(r, vec3(x, 0.82f, -4.79f), vec3(0.08f), look.steel);

    // a pot with a lid on the first burner, a frying pan with an egg on the second, a kettle on the third
    cylinder(r, vec3(-5.5f, 1.15f, -5.55f), vec3(0.42f, 0.35f, 0.42f), look.steel);
    r.draw(s.dome, pose.place(vec3(-5.5f, 1.33f, -5.55f), vec3(0.44f, 0.25f, 0.44f)), look.steel);
    sphere(r, vec3(-5.5f, 1.47f, -5.55f), vec3(0.08f), look.dark);
    for (float x : { -0.28f, 0.28f }) box(r, vec3(-5.5f + x, 1.25f, -5.55f), vec3(0.14f, 0.04f, 0.05f), look.dark);
    cylinder(r, vec3(-4.5f, 1.0f, -5.55f), vec3(0.5f, 0.07f, 0.5f), look.dark);
    box(r, vec3(-4.05f, 1.0f, -5.55f), vec3(0.4f, 0.04f, 0.07f), look.dark);
    cylinder(r, vec3(-4.5f, 1.04f, -5.55f), vec3(0.28f, 0.02f, 0.28f), look.white);
    sphere(r, vec3(-4.5f, 1.06f, -5.55f), vec3(0.1f), look.orange);
    sphere(r, vec3(-5.5f, 1.14f, -5.05f), vec3(0.35f), look.red);                                  // kettle (not on a glowing burner)
    box(r, vec3(-5.5f + 0.22f, 1.17f, -5.05f), vec3(0.2f, 0.05f, 0.05f), look.red);

    box(r, vec3(-5.0f, 2.5f, -5.3f), vec3(2.0f, 0.5f, 1.0f), look.steel);
    cylinder(r, vec3(-5.0f, 3.575f, -5.3f), vec3(0.5f, 1.65f, 0.5f), look.steel);

    for (int k = 0; k < 3; k++) {
        float phase = std::fmod(time * 0.45f + k / 3.0f, 1.0f);
        Material puff = look.steam;
        puff.alpha = 0.5f * (1.0f - phase);
        sphere(r, vec3(-5.5f + 0.06f * std::sin(time * 3.0f + k * 2.0f), 1.55f + phase * 0.6f, -5.55f), vec3(0.12f + 0.3f * phase), puff);
    }

    box(r, vec3(-2.7f, 0.45f, -5.3f), vec3(1.6f, 0.9f, 1.0f), look.steel);
    box(r, vec3(-2.7f, 0.91f, -5.3f), vec3(1.0f, 0.02f, 0.6f), look.dark);
    cylinder(r, vec3(-2.7f, 1.095f, -5.6f), vec3(0.06f, 0.35f, 0.06f), look.steel);
    box(r, vec3(-2.7f, 1.27f, -5.45f), vec3(0.06f, 0.06f, 0.3f), look.steel);
    box(r, vec3(-2.7f, 1.8f, -5.68f), vec3(1.6f, 0.05f, 0.3f), look.lightWood);
    const Material* lids[3] = { &look.orange, &look.green, &look.red };
    for (int i = 0; i < 3; i++) {
        float x = -3.2f + 0.5f * i;
        cylinder(r, vec3(x, 1.975f, -5.68f), vec3(0.2f, 0.3f, 0.2f), look.jar);
        cylinder(r, vec3(x, 2.15f, -5.68f), vec3(0.2f, 0.05f, 0.2f), *lids[i]);
    }

    box(r, vec3(-4.6f, 0.45f, -3.3f), vec3(2.4f, 0.9f, 0.9f), look.wood);
    box(r, vec3(-4.6f, 0.92f, -3.3f), vec3(2.5f, 0.05f, 1.0f), look.lightWood);
    box(r, vec3(-5.3f, 0.96f, -3.3f), vec3(0.7f, 0.03f, 0.45f), look.tan);
    sphere(r, vec3(-5.45f, 1.05f, -3.35f), vec3(0.16f), look.red);
    sphere(r, vec3(-5.25f, 1.05f, -3.2f), vec3(0.16f), look.red);
    sphere(r, vec3(-5.2f, 1.0f, -3.45f), vec3(0.3f, 0.09f, 0.09f), look.orange);
    box(r, vec3(-4.85f, 0.965f, -3.3f), vec3(0.3f, 0.012f, 0.05f), look.steel);
    box(r, vec3(-4.64f, 0.972f, -3.3f), vec3(0.12f, 0.025f, 0.05f), look.dark);
    cylinder(r, vec3(-3.9f, 1.005f, -3.3f), vec3(0.4f, 0.12f, 0.4f), look.white);
    sphere(r, vec3(-3.9f, 1.07f, -3.3f), vec3(0.35f, 0.2f, 0.35f), look.green);

    box(r, vec3(-4.925f, 0.55f, -1.6f), vec3(5.85f, 1.1f, 0.8f), look.wood);
    box(r, vec3(-4.925f, 1.13f, -1.6f), vec3(5.95f, 0.06f, 0.95f), look.lightWood);
    for (int k = 0; k < 4; k++) cylinder(r, vec3(-3.0f, 1.18f + 0.03f * k, -1.6f), vec3(0.36f, 0.025f, 0.36f), look.white);
    r.draw(s.dome, pose.place(vec3(-6.4f, 1.16f, -1.6f), vec3(0.3f)), look.gold);
    sphere(r, vec3(-6.4f, 1.33f, -1.6f), vec3(0.07f), look.gold);
    cylinder(r, vec3(-5.0f, 1.17f, -1.6f), vec3(0.4f, 0.02f, 0.4f), look.white);
    sphere(r, vec3(-5.0f, 1.23f, -1.6f), vec3(0.30f, 0.10f, 0.30f), look.tan);
    cylinder(r, vec3(-5.0f, 1.28f, -1.6f), vec3(0.30f, 0.05f, 0.30f), look.wood);
    cylinder(r, vec3(-5.0f, 1.31f, -1.6f), vec3(0.34f, 0.03f, 0.34f), look.green);
    r.draw(s.dome, pose.place(vec3(-5.0f, 1.33f, -1.6f), vec3(0.30f)), look.tan);

    // bin
    cylinder(r, vec3(-1.3f, 0.35f, -5.4f), vec3(0.45f, 0.7f, 0.45f), look.steel);
    cylinder(r, vec3(-1.3f, 0.72f, -5.4f), vec3(0.48f, 0.05f, 0.48f), look.dark);
}

void Restaurant::drawCashier(Renderer& r)
{
    Material glow = look.white; glow.color = { 0.4f, 0.95f, 0.85f }; glow.emissive = 1.0f;

    box(r, vec3(4.2f, 0.55f, 4.6f), vec3(3.2f, 1.1f, 1.0f), look.wood);                  // counter
    box(r, vec3(4.2f, 1.13f, 4.6f), vec3(3.3f, 0.06f, 1.1f), look.lightWood);             // counter top (1.10 .. 1.16)
    box(r, vec3(4.2f, 0.85f, 4.09f), vec3(3.0f, 0.12f, 0.02f), look.gold);                // gold stripe on the front

    // cash register: base, 9 keys, stand, screen, drawer
    box(r, vec3(3.5f, 1.25f, 4.65f), vec3(0.6f, 0.18f, 0.45f), look.dark);
    for (int i = 0; i < 9; i++)
        box(r, vec3(3.35f + 0.12f * (i % 3), 1.355f, 4.55f + 0.1f * (i / 3)), vec3(0.08f, 0.03f, 0.07f), look.steel);
    box(r, vec3(3.5f, 1.42f, 4.8f), vec3(0.06f, 0.15f, 0.06f), look.dark);
    box(r, vec3(3.5f, 1.65f, 4.8f), vec3(0.5f, 0.3f, 0.04f), look.dark);
    box(r, vec3(3.5f, 1.65f, 4.775f), vec3(0.44f, 0.24f, 0.01f), glow);                   // the glowing side looks at the customers
    box(r, vec3(3.5f, 1.2f, 4.41f), vec3(0.5f, 0.04f, 0.02f), look.gold);

    // card terminal, service bell, tip jar with coins
    box(r, vec3(4.3f, 1.19f, 4.4f), vec3(0.15f, 0.05f, 0.25f), look.dark);
    box(r, vec3(4.3f, 1.22f, 4.37f), vec3(0.11f, 0.01f, 0.1f), glow);
    r.draw(s.dome, pose.place(vec3(5.0f, 1.16f, 4.4f), vec3(0.3f)), look.gold);
    sphere(r, vec3(5.0f, 1.33f, 4.4f), vec3(0.07f), look.gold);
    for (int i = 0; i < 5; i++)
        sphere(r, vec3(5.45f + 0.04f * (i % 2 ? 1 : -1), 1.2f + 0.04f * i, 4.5f), vec3(0.14f, 0.03f, 0.14f), look.gold);
    cylinder(r, vec3(5.45f, 1.36f, 4.5f), vec3(0.3f, 0.4f, 0.3f), look.jar);

    // the cashier's stool
    cylinder(r, vec3(3.9f, 0.04f, 5.4f), vec3(0.45f, 0.06f, 0.45f), look.dark);
    cylinder(r, vec3(3.9f, 0.36f, 5.4f), vec3(0.08f, 0.7f, 0.08f), look.steel);
    cylinder(r, vec3(3.9f, 0.74f, 5.4f), vec3(0.42f, 0.10f, 0.42f), look.cushion[0]);

    // menu board on the right wall with four coloured price lines
    box(r, vec3(HALF_W - 0.2f, 1.9f, 4.3f), vec3(0.06f, 1.2f, 1.8f), look.board);
    Material lines[4] = { look.orange, look.tan, look.red, look.green };
    for (int i = 0; i < 4; i++)
        box(r, vec3(HALF_W - 0.24f, 2.3f - 0.25f * i, 4.3f), vec3(0.02f, 0.08f, 1.0f + 0.1f * (i % 2)), lines[i]);
}

void Restaurant::drawAquarium(Renderer& r)
{
    box(r, vec3(3.2f, 0.4f, -5.2f), vec3(3.0f, 0.8f, 1.0f), look.wood);                   // cabinet
    box(r, vec3(3.2f, 0.82f, -5.2f), vec3(3.1f, 0.04f, 1.1f), look.dark);
    Material sand; sand.color = { 0.90f, 0.78f, 0.52f }; sand.texture = s.sand; sand.uvScale = { 4, 1 };
    box(r, vec3(3.2f, 0.9f, -5.2f), vec3(2.7f, 0.12f, 0.8f), sand);
    sphere(r, vec3(2.4f, 1.15f, -5.3f), vec3(0.14f, 0.6f, 0.14f), look.green);             // two plants and a stone
    sphere(r, vec3(3.9f, 1.1f, -5.05f), vec3(0.14f, 0.5f, 0.14f), look.green);
    sphere(r, vec3(3.0f, 1.0f, -5.35f), vec3(0.4f, 0.25f, 0.3f), look.steel);
    box(r, vec3(3.2f, 2.13f, -5.2f), vec3(2.9f, 0.06f, 1.0f), look.dark);                 // lid with a light strip
    Material bar = look.white; bar.emissive = 1.0f;
    box(r, vec3(3.2f, 2.095f, -5.2f), vec3(2.4f, 0.02f, 0.2f), bar);

    // three fish swim left and right. They look where they are going.
    Material yellow; yellow.color = { 1.0f, 0.85f, 0.2f };
    Material blue;   blue.color = { 0.3f, 0.5f, 0.95f };
    Material bodies[3] = { look.orange, yellow, blue };
    for (int i = 0; i < 3; i++) {
        float phase = i * 2.1f, speed = 0.7f + 0.15f * i;
        float x = 3.2f + 1.0f * std::sin(time * speed + phase);
        float heading = std::cos(time * speed + phase) >= 0.0f ? 0.0f : 180.0f;
        vec3 p(x, 1.45f + 0.28f * (i - 1) + 0.05f * std::sin(time * 2.0f + i), -5.2f + 0.15f * (i - 1));
        drawFish(r, pose.place(p, vec3(1.0f), heading), 0.4f, 25.0f * std::sin(time * 8.0f + i), bodies[i], look.red);
    }

    box(r, vec3(3.2f, 1.45f, -5.2f), vec3(2.8f, 1.3f, 0.9f), look.water);                  // the glass (drawn after the sorting)
}

void Restaurant::drawDining(Renderer& r)
{
    drawTables(r, false);
    for (const vec2& l : LAMPS) drawLamp(r, l.x, l.y);
    drawAquarium(r);
}

void Restaurant::drawPlaza(Renderer& r)
{
    drawTables(r, true);

    // the sign: a big fish on a pole, its tail moves
    cylinder(r, vec3(7.2f, 2.3f, 12.0f), vec3(0.2f, 4.6f, 0.2f), look.trim);
    drawFish(r, pose.place(vec3(7.2f, 4.9f + 0.08f * std::sin(time * 1.5f), 12.0f), vec3(1.0f)), 2.4f, 20.0f * std::sin(time * 2.0f), look.orange, look.red);

    // lamp posts at the two front corners
    Material bulb; bulb.color = { 1.0f, 0.9f, 0.55f }; bulb.emissive = 1.0f;
    for (float x : { -8.0f, 8.0f }) {
        cylinder(r, vec3(x, 1.5f, 13.3f), vec3(0.12f, 3.0f, 0.12f), look.dark);
        sphere(r, vec3(x, 3.1f, 13.3f), vec3(0.5f), bulb);
    }
    // planters with bushes
    for (float x : { -3.2f, 3.2f }) {
        box(r, vec3(x, 0.35f, 13.2f), vec3(1.2f, 0.6f, 0.6f), look.wood);
        sphere(r, vec3(x, 0.95f, 13.2f), vec3(0.9f, 0.8f, 0.7f), look.green);
    }
}

void Restaurant::draw(Renderer& r)
{
    drawShell(r);
    drawKitchen(r);
    drawCashier(r);
    drawDining(r);
    drawPlaza(r);
}
