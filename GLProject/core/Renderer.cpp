#include "core/Renderer.h"
#include "tools/Textures.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <string>

Renderer::Renderer()
    : shader("./shaders/vs/City.vs", "./shaders/fs/City.fs"),
      whiteTexture(loadTextures({ "./textures/white.png" })[0])
{
}

void Renderer::clearLights() { lights.clear(); spot = SpotLight{}; }
void Renderer::addLight(const PointLight& l) { if (lights.size() < 8) lights.push_back(l); }
void Renderer::setSpot(const SpotLight& l) { spot = l; }

void Renderer::begin(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& eyePos)
{
    eye = eyePos;
    transparent.clear();

    const glm::vec3 shallow(0.12f, 0.50f, 0.66f), deep(0.01f, 0.06f, 0.14f);
    glm::vec3 sky = glm::mix(deep, shallow, glm::smoothstep(-15.0f, 12.0f, eye.y));
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glClearColor(sky.r, sky.g, sky.b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    shader.use();
    shader.setMat4("view", view);
    shader.setMat4("projection", projection);
    shader.setVec3("viewPos", eye);
    shader.setInt("textureSample", 0);
    shader.setVec3("shallowColor", shallow);
    shader.setVec3("deepColor", deep);
    shader.setFloat("fogDensity", 0.017f);

#pragma region Light Settings
    // Directional light (the sun through the water)
    shader.setVec3("dirLight.direction", -0.3f, -1.0f, -0.2f);
    shader.setVec3("dirLight.ambient", 0.30f, 0.30f, 0.30f);
    shader.setVec3("dirLight.diffuse", 0.55f, 0.70f, 0.75f);
    shader.setVec3("dirLight.specular", 0.55f, 0.70f, 0.75f);
    // Point lights
    shader.setInt("pointLightCount", (int)lights.size());
    for (size_t i = 0; i < lights.size(); i++) {
        std::string name = "pointLights[" + std::to_string(i) + "].";
        shader.setVec3(name + "position", lights[i].position);
        shader.setVec3(name + "ambient", lights[i].color * 0.05f);
        shader.setVec3(name + "diffuse", lights[i].color);
        shader.setVec3(name + "specular", lights[i].color);
        shader.setFloat(name + "constant", lights[i].constant);
        shader.setFloat(name + "linear", lights[i].linear);
        shader.setFloat(name + "quadratic", lights[i].quadratic);
    }
    // SpotLight
    shader.setVec3("spotLight.position", spot.position);
    shader.setVec3("spotLight.direction", spot.direction);
    shader.setVec3("spotLight.ambient", 0.0f, 0.0f, 0.0f);
    shader.setVec3("spotLight.diffuse", spot.color);
    shader.setVec3("spotLight.specular", spot.color);
    shader.setFloat("spotLight.constant", spot.constant);
    shader.setFloat("spotLight.linear", spot.linear);
    shader.setFloat("spotLight.quadratic", spot.quadratic);
    shader.setFloat("spotLight.cutOff", glm::cos(glm::radians(16.0f)));
    shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(24.0f)));
#pragma endregion
}

void Renderer::draw(Drawable& shape, const glm::mat4& model, const Material& material)
{
    if (material.alpha < 1.0f) transparent.push_back({ &shape, model, material });
    else submit(shape, model, material);
}

void Renderer::submit(Drawable& shape, const glm::mat4& model, const Material& m)
{
    shader.setVec3("material.ambient", m.ambient);
    shader.setVec3("material.diffuse", m.diffuse);
    shader.setVec3("material.specular", m.specular);
    shader.setFloat("material.shininess", m.shininess);
    shader.setFloat("emissive", m.emissive);
    shader.setVec2("uvScale", m.uvScale);
    glActiveTexture(GL_TEXTURE0);

    shape.transformation(model);
    shape.setColor(glm::vec4(m.color, m.alpha));
    shape.setTexture(m.texture ? m.texture : whiteTexture);
    shape.draw(shader);
}

void Renderer::end()
{
    auto distance = [this](const Pending& p) { return glm::length(glm::vec3(p.model[3]) - eye); };
    std::sort(transparent.begin(), transparent.end(),
              [&](const Pending& a, const Pending& b) { return distance(a) > distance(b); });
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    for (const Pending& p : transparent) submit(*p.shape, p.model, p.material);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}
