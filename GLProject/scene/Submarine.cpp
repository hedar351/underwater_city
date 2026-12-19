#include "scene/Submarine.h"
#include <cmath>
#include <glm/gtc/constants.hpp>

using glm::vec3;

Submarine::Submarine(ShapeLibrary& shapes, const CollisionWorld& col, vec3 position)
    : s(shapes), collision(col), pos(position)
{
}

vec3 Submarine::forward() const
{
    return { cos(glm::radians(yaw)), 0, sin(glm::radians(yaw)) };
}

void Submarine::update(float dt, const Input& in, const vec3&)
{
    if (!driven) return;
    yaw += 60.0f * dt * float(in.right - in.left);
    float go = float(in.forward - in.back), rise = float(in.up - in.down);
    vec3 wanted = pos + (forward() * go * 6.0f + vec3(0, rise * 3.0f, 0)) * dt;
    pos = collision.move(pos, wanted, 1.5f);
    propeller += go * 720.0f * dt;
}

void Submarine::addLights(Renderer& r)
{
    SpotLight head;
    head.position = pos + forward() * 2.2f;
    head.direction = glm::normalize(forward() + vec3(0, -0.12f, 0));
    head.color = vec3(2.5f, 2.4f, 1.9f);
    r.setSpot(head);
}

void Submarine::draw(Renderer& r)
{
    Material hull;  hull.color = { 0.95f, 0.55f, 0.15f }; hull.specular = glm::vec3(0.7f); hull.shininess = 48;
    Material dark;  dark.color = { 0.22f, 0.25f, 0.3f };
    Material glass; glass.color = { 0.55f, 0.85f, 1.0f }; glass.alpha = 0.35f; glass.specular = glm::vec3(1.0f); glass.shininess = 128;

    // local space: +Z is the front
    glm::mat4 m = place(pos, vec3(1.0f), 90.0f - yaw);

    if (driven) {                       // cockpit seen from the inside
        r.draw(s.torus, m * place(vec3(0, 0.5f, 1.9f), vec3(1.65f, 1.0f, 1.0f)), hull);
        r.draw(s.box, m * place(vec3(0, 0.0f, 1.9f), vec3(1.4f, 0.14f, 0.3f)), dark);
        for (int i = -2; i <= 2; i++) {
            Material button; button.color = { i % 2 ? 1.0f : 0.2f, 0.8f, 0.3f }; button.emissive = 1.0f;
            r.draw(s.sphere, m * place(vec3(i * 0.2f, 0.09f, 1.82f), vec3(0.06f)), button);
        }
        return;
    }

    r.draw(s.sphere, m * place(vec3(0), vec3(2.2f, 2.0f, 4.0f)), hull);
    r.draw(s.cylinder, m * place(vec3(0, 1.2f, 0), vec3(1.0f, 0.8f, 1.2f)), hull);
    r.draw(s.cylinder, m * place(vec3(0, 1.9f, 0), vec3(0.12f, 0.8f, 0.12f)), dark);
    r.draw(s.sphere, m * place(vec3(0, 0.2f, 1.75f), vec3(0.9f)), glass);
    for (int side = -1; side <= 1; side += 2)
        for (float z : { -0.6f, 0.6f }) {
            r.draw(s.torus, m * place(vec3(side * 1.06f, 0.15f, z), vec3(0.55f), 90.0f), dark);
            r.draw(s.cylinder, glm::rotate(m * place(vec3(side * 1.03f, 0.15f, z), vec3(1.0f)),
                   glm::half_pi<float>(), vec3(0, 0, 1)) * place(vec3(0), vec3(0.5f, 0.08f, 0.5f)), glass);
        }
    glm::mat4 tail = glm::rotate(m * place(vec3(0, 0, -2.2f), vec3(1.0f)), glm::radians(propeller), vec3(0, 0, 1));
    r.draw(s.box, tail * place(vec3(0), vec3(1.4f, 0.2f, 0.08f)), dark);
    r.draw(s.box, tail * place(vec3(0), vec3(0.2f, 1.4f, 0.08f)), dark);
}
