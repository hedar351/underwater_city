#pragma once
#include <vector>
#include "scene/Pose.h"
#include "scene/SceneObject.h"


class Restaurant : public SceneObject {
public:
    Restaurant(ShapeLibrary& shapes, CollisionWorld& collision, glm::vec3 position, float yaw = 0.0f);
    void update(float dt, const Input& input, const glm::vec3& user) override;
    void addLights(Renderer& renderer) override;
    void draw(Renderer& renderer) override;

private:
    // a box in LOCAL coordinates: used for wall pieces (drawn AND solid)
    struct Box { glm::vec3 centre, size; };

    // all the colours and textures, made once
    struct Look {
        Material wall, floorWood, tile, plaza, roof, trim, wood, lightWood, steel, dark, white, gold,
                 cloth[2], cushion[2], curtain, glass, water, jar, steam, red, green, orange, tan, board, mint;
    };

    // small drawing helpers, all positions are LOCAL
    void box(Renderer& r, glm::vec3 centre, glm::vec3 size, const Material& m, float yaw = 0.0f);
    void cylinder(Renderer& r, glm::vec3 centre, glm::vec3 size, const Material& m);
    void sphere(Renderer& r, glm::vec3 centre, glm::vec3 size, const Material& m);
    void drawFish(Renderer& r, const glm::mat4& base, float k, float wiggle, const Material& body, const Material& fin);
    void drawChair(Renderer& r, glm::vec3 at, float yaw, const Material& cushion);
    void drawTable(Renderer& r, glm::vec3 at, const Material& cloth, bool parasol);
    void drawTables(Renderer& r, bool outdoor);     // every table of one kind, with its chairs
    void drawLamp(Renderer& r, float x, float z);

    // one function per part of the building
    void drawShell(Renderer& r);
    void drawKitchen(Renderer& r);
    void drawCashier(Renderer& r);
    void drawDining(Renderer& r);
    void drawAquarium(Renderer& r);
    void drawPlaza(Renderer& r);

    ShapeLibrary& s;
    CollisionWorld& collision;
    Pose pose;
    Look look;
    std::vector<Box> walls, glass;         
    int doorCollider;
    bool doorOpen = false, lampsOn = true, curtainClosed = false;
    float doorAngle = 0, curtain = 0.25f, time = 0;
};
