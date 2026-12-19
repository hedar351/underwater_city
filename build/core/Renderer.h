#pragma once
#include <learnopengl/shader_m.h>
#include <glm/glm.hpp>
#include <vector>
#include "core/Material.h"
#include "tools/Drawable.h"

struct PointLight {
    glm::vec3 position; glm::vec3 color;
    float constant = 1.0f, linear = 0.09f, quadratic = 0.05f;
};
struct SpotLight {
    glm::vec3 position{ 0 }, direction{ 0, 0, -1 }, color{ 0 };
    float constant = 1.0f, linear = 0.04f, quadratic = 0.01f;
};

// The only class that talks to the shader. Scene objects just call draw().
class Renderer {
public:
    Renderer();

    // lights are collected every frame, so switching a lamp off is just not adding it
    void clearLights();
    void addLight(const PointLight& light);
    void setSpot(const SpotLight& light);

    void begin(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& eye);
    void draw(Drawable& shape, const glm::mat4& model, const Material& material);
    void end();                        // draws the transparent things, far to near

private:
    struct Pending { Drawable* shape; glm::mat4 model; Material material; };
    void submit(Drawable& shape, const glm::mat4& model, const Material& material);

    Shader shader;
    unsigned int whiteTexture;
    glm::vec3 eye{ 0 };
    std::vector<PointLight> lights;
    SpotLight spot;
    std::vector<Pending> transparent;
};
