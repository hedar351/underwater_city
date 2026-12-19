#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <functional>
#include <vector>
#include "tools/Drawable.h"

struct ShapeVertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 uv;
};

class Shape : public Drawable {
public:
    Shape(const std::vector<ShapeVertex>& vertices, const std::vector<unsigned int>& indices);
    ~Shape();
    Shape(const Shape&) = delete;              
    Shape& operator=(const Shape&) = delete;
    Shape(Shape&& other) noexcept;

    void draw(Shader& shader) override;

    // All shapes are centred on the origin and 1 unit big.
    static Shape sphere(float maxAngle = 180.0f);          // 90 = dome
    static Shape cylinder(float topRadiusRatio = 1.0f);    // 0 = cone
    static Shape torus(float tubeRadius = 0.06f);          // lies in the XY plane
    static Shape terrain(float size, int cells, const std::function<float(float, float)>& height);

private:
    unsigned int vao = 0, vbo = 0, ebo = 0;
    int indexCount = 0;
};
