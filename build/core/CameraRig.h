#pragma once
#include <glm/glm.hpp>
#include <learnopengl/camera.h>
#include "core/Collision.h"
#include "core/Input.h"

enum class CameraMode { FreeRoam, Orbit, DriverSeat };

class CameraRig {
public:
    void update(const Input& input, float dt, const CollisionWorld& collision);
    // in driver mode the vehicle tells the camera where the seat is
    void sit(const glm::vec3& seat, float vehicleYaw);

    CameraMode mode() const { return current; }
    glm::vec3 position() const { return eye; }
    glm::vec3 front() const;
    glm::mat4 view() const;

private:
    CameraMode current = CameraMode::FreeRoam;
    Camera camera{ glm::vec3(0.0f, 3.0f, 20.0f), glm::vec3(0.0f, 1.0f, 0.0f), -90.0f, -5.0f };   // lecture camera
    glm::vec3 eye = camera.Position;
    glm::vec3 orbitTarget{ 0, 2.0f, 0 };
    float orbitYaw = 60, orbitPitch = 25, orbitDistance = 30;
    float headYaw = 0, headPitch = 0;      // looking around inside the vehicle
    float seatYaw = -90;
};
