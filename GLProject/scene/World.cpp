#include "scene/World.h"
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>

#include "scene/Rocket.h"
#include "scene/Seabed.h"

#include "scene/CabinHouse.h"
#include "scene/HelmetHouse.h"
#include "scene/ShellHouse.h"
#include "scene/TowerHouse.h"

#include "scene/Layout.h"
#include "scene/Pose.h"
#include "scene/Restaurant.h"

#include "scene/Harbour.h"
#include "scene/HarbourArea.h"
#include "scene/HarbourOffice.h"
#include "scene/Boat.h"

#include "scene/ParkArea.h"
#include "scene/FerrisWheel.h"
#include "scene/Carousel.h"
#include "scene/TicketKiosk.h"
#include "scene/CoralReef.h"

using glm::vec3;

World::World()
{
    // Seabed
    objects.push_back(
        std::make_unique<Seabed>(shapes, collision)
    );

    const vec3 middle(0, 0, 0);

    // =========================================
    // REGION 1: HOUSE DISTRICT
    // Five houses arranged on an arc
    // =========================================

    const float ARC_RADIUS = 15.0f;

    auto onArc = [&](float degrees) {
        float a = glm::radians(degrees);
        return vec3(
            ARC_RADIUS * std::cos(a),
            0,
            ARC_RADIUS * std::sin(a)
        );
    };

    vec3 p;

    p = onArc(100);
    objects.push_back(
        std::make_unique<TowerHouse>(
            shapes, collision, p, facing(p, middle)
        )
    );

    p = onArc(140);
    objects.push_back(
        std::make_unique<ShellHouse>(
            shapes, collision, p, facing(p, middle)
        )
    );

    p = onArc(180);
    objects.push_back(
        std::make_unique<HelmetHouse>(
            shapes, collision, p, facing(p, middle)
        )
    );

    p = onArc(220);
    objects.push_back(
        std::make_unique<ShellHouse>(
            shapes, collision, p, facing(p, middle)
        )
    );

    p = onArc(260);
    objects.push_back(
        std::make_unique<CabinHouse>(
            shapes, collision, p, facing(p, middle)
        )
    );

    // =========================================
    // REGION 2: RESTAURANT AND PLAZA
    // =========================================

    objects.push_back(
        std::make_unique<Restaurant>(
            shapes,
            collision,
            layout::RESTAURANT,
            facing(layout::RESTAURANT, middle)
        )
    );

    // =========================================
    // REGION 3: FUN PARK
    // =========================================

    vec3 kiosk(0, 0, 30);

    objects.push_back(
        std::make_unique<TicketKiosk>(
            shapes, collision, kiosk, facing(kiosk, middle)
        )
    );

    objects.push_back(
        std::make_unique<FerrisWheel>(
            shapes, collision, vec3(-8, 0, 42)
        )
    );

    objects.push_back(
        std::make_unique<Carousel>(
            shapes, collision, vec3(8, 0, 40)
        )
    );

    objects.push_back(
        std::make_unique<CoralReef>(
            shapes,
            collision,
            vec3(park::REEF_X, 0, park::REEF_Z)
        )
    );

    // =========================================
    // REGION 4: SUBMARINE AND ROCKET
    // =========================================

    auto sub = std::make_unique<Submarine>(
        shapes, collision, vec3(4, 1.8f, 6)
    );

    submarine = sub.get();

    objects.push_back(std::move(sub));

    objects.push_back(
        std::make_unique<Rocket>(
            shapes, collision, vec3(11, 0, -6)
        )
    );

    // =========================================
    // REGION 5: HARBOUR
    // =========================================

    objects.push_back(
        std::make_unique<Harbour>(shapes, collision)
    );

    // Harbour office
    vec3 office(22, 0, -26);

    objects.push_back(
        std::make_unique<HarbourOffice>(
            shapes,
            collision,
            office,
            facing(
                office,
                vec3(harbour::PIER_X, 0, harbour::SHORE_Z)
            )
        )
    );

    // Boats
    objects.push_back(
        std::make_unique<Boat>(
            shapes, vec3(20.0f, 1.7f, -32.5f), 90.0f
        )
    );

    objects.push_back(
        std::make_unique<Boat>(
            shapes, vec3(7.5f, 1.7f, -32.5f), 90.0f
        )
    );

    objects.push_back(
        std::make_unique<Boat>(
            shapes, vec3(14.0f, 1.7f, -44.8f), 90.0f
        )
    );
}

// =========================================
// UPDATE
// =========================================

void World::update(float dt, const Input& input)
{
    rig.update(input, dt, collision);

    submarine->setDriven(
        rig.mode() == CameraMode::DriverSeat
    );

    for (auto& o : objects)
        o->update(dt, input, rig.position());

    if (rig.mode() == CameraMode::DriverSeat)
    {
        rig.sit(
            submarine->seat(),
            submarine->heading()
        );
    }
}

// =========================================
// RENDER
// =========================================

void World::render(float aspect)
{
    renderer.clearLights();

    for (auto& o : objects)
        o->addLights(renderer);

    glm::mat4 projection = glm::perspective(
        glm::radians(55.0f),
        aspect,
        0.1f,
        200.0f
    );

    renderer.begin(
        rig.view(),
        projection,
        rig.position()
    );

    for (auto& o : objects)
        o->draw(renderer);

    renderer.end();
}
// #include "scene/World.h"
// #include <glm/gtc/matrix_transform.hpp>
// #include "scene/Rocket.h"
// #include "scene/Seabed.h"
// #include <cmath>
// #include "scene/CabinHouse.h"
// #include "scene/HelmetHouse.h"
// #include "scene/Pose.h"
// #include "scene/ShellHouse.h"
// #include "scene/TowerHouse.h"
// #include "scene/Harbour.h"
// #include "scene/HarbourArea.h"
// #include "scene/HarbourOffice.h"
// #include "scene/Boat.h"
// #include "scene/ParkArea.h"
// #include "scene/FerrisWheel.h"
// #include "scene/Carousel.h"
// #include "scene/TicketKiosk.h"
// #include "scene/CoralReef.h"

// using glm::vec3;

// World::World()
// {
//     objects.push_back(std::make_unique<Seabed>(shapes, collision));
//     // region 1: the house district.
  
//     const vec3 middle(0, 0, 0);
//     const float ARC_RADIUS = 15.0f;
//     auto onArc = [&](float degrees) {
//         float a = glm::radians(degrees);
//         return vec3(ARC_RADIUS * std::cos(a), 0, ARC_RADIUS * std::sin(a));
//     };
//     vec3 p;
//     p = onArc(100); objects.push_back(std::make_unique<TowerHouse>(shapes, collision, p, facing(p, middle)));
//     p = onArc(140); objects.push_back(std::make_unique<ShellHouse>(shapes, collision, p, facing(p, middle)));
//     p = onArc(180); objects.push_back(std::make_unique<HelmetHouse>(shapes, collision, p, facing(p, middle)));
//     p = onArc(220); objects.push_back(std::make_unique<ShellHouse>(shapes, collision, p, facing(p, middle)));
//     p = onArc(260); objects.push_back(std::make_unique<CabinHouse>(shapes, collision, p, facing(p, middle)));
//     // region 2: restaurant  -> new class here
//         // region 3: the fun park, south of the houses
//     vec3 kiosk(0, 0, 30);
//     objects.push_back(std::make_unique<TicketKiosk>(shapes, collision, kiosk, facing(kiosk, middle)));
//     objects.push_back(std::make_unique<FerrisWheel>(shapes, collision, vec3(-8, 0, 42)));
//     objects.push_back(std::make_unique<Carousel>(shapes, collision, vec3(8, 0, 40)));
//     objects.push_back(std::make_unique<CoralReef>(shapes, collision, vec3(park::REEF_X, 0, park::REEF_Z)));
//     // region 4: harbour
//     auto sub = std::make_unique<Submarine>(shapes, collision, vec3(4, 1.8f, 6));
//     submarine = sub.get();
//     objects.push_back(std::move(sub));
//     objects.push_back(std::make_unique<Rocket>(shapes, collision, vec3(11, 0, -6)));
//     // region 4, the harbour part: a pier over the trench, the office on the shore, a boat
//     objects.push_back(std::make_unique<Harbour>(shapes, collision));
//     vec3 office(22, 0, -26);
//     objects.push_back(std::make_unique<HarbourOffice>(shapes, collision, office, facing(office, vec3(harbour::PIER_X, 0, harbour::SHORE_Z))));
//         objects.push_back(std::make_unique<Boat>(shapes, vec3(20.0f, 1.7f, -32.5f), 90.0f));     // the one you had
//     objects.push_back(std::make_unique<Boat>(shapes, vec3(7.5f, 1.7f, -32.5f), 90.0f));      // west of the pier
//     objects.push_back(std::make_unique<Boat>(shapes, vec3(14.0f, 1.7f, -44.8f), 90.0f));     // north side of the T head
// }

// void World::update(float dt, const Input& input)
// {
//     rig.update(input, dt, collision);
//     submarine->setDriven(rig.mode() == CameraMode::DriverSeat);
//     for (auto& o : objects) o->update(dt, input, rig.position());
//     if (rig.mode() == CameraMode::DriverSeat) rig.sit(submarine->seat(), submarine->heading());
// }

// void World::render(float aspect)
// {
//     renderer.clearLights();
//     for (auto& o : objects) o->addLights(renderer);
//     glm::mat4 projection = glm::perspective(glm::radians(55.0f), aspect, 0.1f, 200.0f);
//     renderer.begin(rig.view(), projection, rig.position());
//     for (auto& o : objects) o->draw(renderer);
//     renderer.end();
// }

