#pragma once
#include "scene/Pose.h"
#include "scene/SceneObject.h"

// The ticket kiosk at the entrance of the fun park: a glass service window with a striped awning,
// a side door (E), a ceiling lamp (L), a table with a ticket machine, a stool, posters and a flag.
class TicketKiosk : public SceneObject {
public:
    TicketKiosk(ShapeLibrary& shapes, CollisionWorld& collision, glm::vec3 position, float yaw = 0.0f);
    void update(float dt, const Input& input, const glm::vec3& user) override;
    void addLights(Renderer& renderer) override;
    void draw(Renderer& renderer) override;

private:
    ShapeLibrary& s;
    CollisionWorld& collision;
    Pose pose;
    int doorCollider;
    bool doorOpen = false, lampOn = true;
    float doorAngle = 0, time = 0;
};
