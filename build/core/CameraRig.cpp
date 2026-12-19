#include "core/CameraRig.h"
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>

namespace {
glm::vec3 direction(float yaw, float pitch)
{
    float y = glm::radians(yaw), p = glm::radians(pitch);
    return { cos(y) * cos(p), sin(p), sin(y) * cos(p) };
}
const float LOOK_SPEED = 0.1f;
}

void CameraRig::update(const Input& in, float dt, const CollisionWorld& collision)
{
    if (in.cameraMode == 1) current = CameraMode::FreeRoam;
    if (in.cameraMode == 2) current = CameraMode::Orbit;
    if (in.cameraMode == 3) { current = CameraMode::DriverSeat; headYaw = headPitch = 0; }

    glm::vec2 look = in.look * LOOK_SPEED;
    if (current == CameraMode::FreeRoam) {
        // the lecture camera does the looking and moving, then collision corrects the position
        glm::vec3 before = camera.Position;
        camera.MovementSpeed = in.fast ? 12.0f : 5.0f;
        camera.ProcessMouseMovement(in.look.x, -in.look.y);
        if (in.forward) camera.ProcessKeyboard(FORWARD, dt);
        if (in.back)    camera.ProcessKeyboard(BACKWARD, dt);
        if (in.left)    camera.ProcessKeyboard(LEFT, dt);
        if (in.right)   camera.ProcessKeyboard(RIGHT, dt);
        camera.Position.y += float(in.up - in.down) * camera.MovementSpeed * dt;
        camera.Position = collision.move(before, camera.Position, 0.35f);
        eye = camera.Position;
    } else if (current == CameraMode::Orbit) {
        orbitYaw += look.x;
        orbitPitch = glm::clamp(orbitPitch + look.y, 5.0f, 85.0f);
        orbitDistance = glm::clamp(orbitDistance - in.scroll * 2.0f, 6.0f, 60.0f);
        eye = orbitTarget + direction(orbitYaw, orbitPitch) * orbitDistance;
    } else {
        headYaw = glm::clamp(headYaw + look.x, -100.0f, 100.0f);
        headPitch = glm::clamp(headPitch - look.y, -50.0f, 60.0f);
    }
}

void CameraRig::sit(const glm::vec3& seat, float vehicleYaw)
{
    eye = seat;
    seatYaw = vehicleYaw;
}

glm::vec3 CameraRig::front() const
{
    if (current == CameraMode::Orbit) return glm::normalize(orbitTarget - eye);
    if (current == CameraMode::DriverSeat) return direction(seatYaw + headYaw, headPitch);
    return camera.Front;
}

glm::mat4 CameraRig::view() const { return glm::lookAt(eye, eye + front(), glm::vec3(0, 1, 0)); }
