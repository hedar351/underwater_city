#include "scene/Boat.h"
#include <cmath>
#include <glm/gtc/constants.hpp>
#include "scene/HarbourArea.h"

using glm::vec3;

void Boat::draw(Renderer& r)
{
    // position on the ellipse, plus a slow up and down (heave)
    // float a = time * SPEED;
    // vec3 position = CENTRE + vec3(RADIUS_X * std::cos(a), 0.12f * std::sin(time * 2.0f), RADIUS_Z * std::sin(a));

    // // the boat looks along its path. The direction is the derivative of the position: (-RX sin a, RZ cos a)
    // float yaw = glm::degrees(std::atan2(-RADIUS_X * std::sin(a), RADIUS_Z * std::cos(a)));
    // moored on the south side of the T head

    // vec3 position(20.0f, 1.7f + 0.12f * std::sin(time * 2.0f), -32.2f);
    // float yaw = 90.0f;                      // the nose points to +x
    // glm::mat4 boat = place(position, vec3(1.0f), yaw);

    vec3 at = home + vec3(0, 0.12f * std::sin(time * 2.0f + home.x), 0);
    glm::mat4 boat = place(at, vec3(1.0f), heading);
    boat = glm::rotate(boat, glm::radians(3.0f * std::sin(time * 1.7f)), vec3(0, 0, 1));    // roll
    boat = glm::rotate(boat, glm::radians(2.0f * std::sin(time * 1.3f)), vec3(1, 0, 0));    // pitch

    Material hull;  hull.color = { 0.80f, 0.22f, 0.18f }; hull.specular = glm::vec3(0.6f); hull.shininess = 48;
    Material cream; cream.color = { 0.95f, 0.90f, 0.78f };
    Material white; white.color = { 0.95f, 0.95f, 0.97f };
    Material glass; glass.color = { 0.6f, 0.85f, 1.0f }; glass.alpha = 0.3f; glass.specular = glm::vec3(1.0f); glass.shininess = 96;
    Material lamp;  lamp.color = { 1.0f, 0.85f, 0.4f }; lamp.emissive = 1.0f;

    r.draw(s.box, boat * place(vec3(0), vec3(1.8f, 0.7f, 4.2f)), hull);                       // hull
    r.draw(s.box, boat * place(vec3(0, 0.37f, 0), vec3(1.6f, 0.06f, 4.0f)), cream);           // deck
    // bow: a cone lying down, pointing forward (+z)
    glm::mat4 bow = glm::rotate(boat * place(vec3(0, 0, 2.8f), vec3(1.0f)), glm::half_pi<float>(), vec3(1, 0, 0));
    r.draw(s.cone, glm::scale(bow, vec3(1.8f, 1.4f, 0.7f)), hull);
    // cabin with a glass window (transparency), a roof and a mast with a lamp
    r.draw(s.box, boat * place(vec3(0, 0.8f, -0.6f), vec3(1.2f, 0.8f, 1.4f)), white);
    r.draw(s.box, boat * place(vec3(0, 0.9f, 0.13f), vec3(1.0f, 0.4f, 0.05f)), glass);
    r.draw(s.box, boat * place(vec3(0, 1.24f, -0.6f), vec3(1.3f, 0.08f, 1.5f)), hull);
    r.draw(s.cylinder, boat * place(vec3(0, 1.85f, -0.6f), vec3(0.08f, 1.2f, 0.08f)), cream);
    r.draw(s.sphere, boat * place(vec3(0, 2.5f, -0.6f), vec3(0.22f)), lamp);
}
