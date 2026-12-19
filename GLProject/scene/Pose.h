#pragma once
#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "core/Collision.h"
#include "scene/ShapeLibrary.h"


struct Pose {
    glm::vec3 pos{ 0.0f };
    float yaw = 0.0f;                    

    glm::vec3 at(const glm::vec3& local) const
    {
        glm::mat4 turn = glm::rotate(glm::mat4(1.0f), glm::radians(yaw), glm::vec3(0, 1, 0));
        return pos + glm::vec3(turn * glm::vec4(local, 1.0f));
    }


    glm::mat4 place(const glm::vec3& local, const glm::vec3& size, float extraYaw = 0.0f) const
    {
        return ::place(at(local), size, yaw + extraYaw);
    }

    int addCollider(CollisionWorld& world, const glm::vec3& local, const glm::vec3& size, float extraYaw = 0.0f) const
    {
        return world.addBox(at(local), size, yaw + extraYaw);
    }
};

inline float facing(const glm::vec3& from, const glm::vec3& to)
{
    return glm::degrees(std::atan2(to.x - from.x, to.z - from.z));
}
