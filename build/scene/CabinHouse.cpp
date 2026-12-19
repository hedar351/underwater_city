#include "scene/CabinHouse.h"

using glm::vec3;

namespace {
// centre and size of every wall piece, in LOCAL coordinates. Used for drawing AND collision.
struct Piece { vec3 centre, size; };
const Piece WALLS[] = {
    { { 0, 1.5f, -3 },  { 6, 3, 0.3f } },     // back
    { { -3, 1.5f, 0 },  { 0.3f, 3, 6 } },     // left
    { { 3, 1.5f, 0 },   { 0.3f, 3, 6 } },     // right
    { { -2, 1.5f, 3 },  { 2, 3, 0.3f } },     // front, left of the door
    { { 2, 1.5f, 3 },   { 2, 3, 0.3f } },     // front, right of the door
    { { 0, 2.75f, 3 },  { 2, 0.5f, 0.3f } },  // above the door
};
}

CabinHouse::CabinHouse(ShapeLibrary& shapes, CollisionWorld& collision, vec3 position, float yaw)
    : s(shapes), pose{ position, yaw }
{
    for (const Piece& p : WALLS) pose.addCollider(collision, p.centre, p.size);
}

void CabinHouse::draw(Renderer& r)
{
    Material wall;  wall.color = { 0.75f, 0.55f, 0.35f }; wall.texture = s.wood;
    Material floor; floor.color = { 0.5f, 0.4f, 0.3f };   floor.texture = s.wood; floor.uvScale = { 3, 3 };
    Material roof;  roof.color = { 0.9f, 0.72f, 0.5f };   roof.texture = s.wood; roof.uvScale = { 2, 1 };   // light wood

    for (const Piece& p : WALLS) r.draw(s.box, pose.place(p.centre, p.size), wall);
    r.draw(s.box, pose.place(vec3(0, 0.05f, 0), vec3(6, 0.1f, 6)), floor);
    r.draw(s.cone, pose.place(vec3(0, 4.5f, 0), vec3(9, 3, 9)), roof);
}
