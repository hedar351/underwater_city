#include "scene/HelmetHouse.h"

using glm::vec3;

HelmetHouse::HelmetHouse(ShapeLibrary& shapes, CollisionWorld& collision, vec3 position, float yaw)
    : s(shapes), pose{ position, yaw }
{
    pose.addCollider(collision, vec3(0, 3.5f, 0), vec3(7, 7, 3));
    pose.addCollider(collision, vec3(0, 3.5f, 0), vec3(3, 7, 7));
    pose.addCollider(collision, vec3(0, 3.5f, 0), vec3(5, 7, 5));
}

void HelmetHouse::draw(Renderer& r)
{
    Material brass; brass.color = { 0.85f, 0.65f, 0.25f }; brass.specular = glm::vec3(0.9f); brass.shininess = 64;
    Material dark;  dark.color = { 0.45f, 0.32f, 0.15f };  dark.specular = glm::vec3(0.5f);  dark.shininess = 32;
    Material glass; glass.color = { 0.6f, 0.9f, 1.0f };    glass.alpha = 0.4f; glass.specular = glm::vec3(1.0f); glass.shininess = 128;

    r.draw(s.cylinder, pose.place(vec3(0, 0.5f, 0), vec3(6.4f, 1.0f, 6.4f)), dark);       
    r.draw(s.sphere, pose.place(vec3(0, 3.5f, 0), vec3(7.0f)), brass);                     // the helmet
    r.draw(s.sphere, pose.place(vec3(0, 4.0f, 3.0f), vec3(3.2f, 3.2f, 1.2f)), glass);      // window
    r.draw(s.torus, pose.place(vec3(0, 4.0f, 3.2f), vec3(3.4f)), dark);                    // window frame
    for (int side = -1; side <= 1; side += 2)                                              // side valves
        r.draw(s.sphere, pose.place(vec3(side * 3.6f, 3.5f, 0), vec3(0.8f, 1.6f, 1.6f)), dark);
    r.draw(s.cylinder, pose.place(vec3(0, 7.1f, 0), vec3(0.5f, 0.6f, 0.5f)), dark);        // top valve
    r.draw(s.sphere, pose.place(vec3(0, 7.5f, 0), vec3(0.9f)), brass);
}
