#pragma once
#include <glm/glm.hpp>


struct Material {
    glm::vec3 color{ 1.0f };          
    unsigned int texture = 0;          
    glm::vec3 ambient{ 1.0f };
    glm::vec3 diffuse{ 1.0f };
    glm::vec3 specular{ 0.2f };
    float shininess = 16.0f;
    float alpha = 1.0f;               
    float emissive = 0.0f;             
    glm::vec2 uvScale{ 1.0f };
};
