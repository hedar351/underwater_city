#include "scene/Rocket.h"
#include <cmath>

using glm::vec3;

namespace {
const float SPEED = 4.0f, AMPLITUDE = 2.0f, FREQUENCY = 2.0f;
}

Rocket::Rocket(ShapeLibrary& shapes, CollisionWorld& collision, vec3 position)
    : s(shapes), pad(position)
{
    collision.addBox(pad + vec3(0, 0.4f, 0), vec3(4, 0.8f, 4));
    collision.addBox(pad + vec3(-1.7f, 3, 0), vec3(0.4f, 6, 0.4f));
}

vec3 Rocket::current() const
{
    return pad + vec3(AMPLITUDE * sin(FREQUENCY * t), 2.3f + SPEED * t, 0);
}

void Rocket::update(float dt, const Input& in, const vec3&)
{
    if (in.launch) { flying = !flying; t = 0; }
    if (flying) t += dt;
    if (t * SPEED > 35.0f) { flying = false; t = 0; }
}

void Rocket::addLights(Renderer& r)
{
    if (flying) r.addLight({ current() - vec3(0, 2, 0), vec3(6, 3, 1) });
}

void Rocket::draw(Renderer& r)
{
    Material metal; metal.color = { 0.9f, 0.9f, 0.95f }; metal.specular = glm::vec3(0.8f); metal.shininess = 64;
    Material red;   red.color = { 0.85f, 0.2f, 0.18f };
    Material stone; stone.color = { 0.55f, 0.55f, 0.6f }; stone.texture = s.stone;
    Material glass; glass.color = { 0.5f, 0.8f, 1.0f }; glass.emissive = 0.6f;
    Material fire;  fire.color = { 1.0f, 0.6f, 0.1f }; fire.emissive = 1.0f; fire.alpha = 0.8f;

    r.draw(s.box, place(pad + vec3(0, 0.4f, 0), vec3(4, 0.8f, 4)), stone);
    r.draw(s.box, place(pad + vec3(-1.7f, 3, 0), vec3(0.3f, 6, 0.3f)), red);

    // lean the rocket along the path: the angle comes from the derivative dx/dy
    float slope = flying ? AMPLITUDE * FREQUENCY * cos(FREQUENCY * t) / SPEED : 0.0f;
    glm::mat4 body = glm::translate(glm::mat4(1.0f), current());
    body = glm::rotate(body, -std::atan(slope), vec3(0, 0, 1));

    r.draw(s.cylinder, body * place(vec3(0), vec3(1.2f, 2.6f, 1.2f)), metal);
    r.draw(s.cone, body * place(vec3(0, 1.85f, 0), vec3(1.2f, 1.1f, 1.2f)), red);
    r.draw(s.sphere, body * place(vec3(0, 0.5f, 0.57f), vec3(0.45f, 0.45f, 0.15f)), glass);
    for (int i = 0; i < 3; i++)
        r.draw(s.box, body * place(vec3(0), vec3(1.0f), i * 120.0f)
                           * place(vec3(0.75f, -1.1f, 0), vec3(0.5f, 0.8f, 0.1f)), red);
    if (flying) {
        glm::mat4 flame = body * place(vec3(0, -2.0f, 0), vec3(0.8f, 1.3f + 0.25f * sin(40 * t), 0.8f));
        r.draw(s.cone, glm::rotate(flame, glm::radians(180.0f), vec3(1, 0, 0)), fire);
    }
}
