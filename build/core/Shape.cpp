#include "core/Shape.h"
#include <glm/gtc/constants.hpp>
#include <cmath>
#include <cstddef>

using glm::vec2;
using glm::vec3;

namespace {
void gridIndices(std::vector<unsigned int>& out, unsigned int base, int rows, int cols)
{
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++) {
            unsigned int a = base + r * (cols + 1) + c, b = a + cols + 1;
            out.insert(out.end(), { a, b, a + 1, a + 1, b, b + 1 });
        }
}
const int SLICES = 32;
}

Shape::Shape(const std::vector<ShapeVertex>& vertices, const std::vector<unsigned int>& indices)
    : indexCount((int)indices.size())
{
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(ShapeVertex), vertices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(ShapeVertex), (void*)offsetof(ShapeVertex, position));
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(ShapeVertex), (void*)offsetof(ShapeVertex, normal));
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(ShapeVertex), (void*)offsetof(ShapeVertex, uv));
    for (int i = 0; i < 3; i++) glEnableVertexAttribArray(i);
    glBindVertexArray(0);
}

Shape::Shape(Shape&& o) noexcept : Drawable(o), vao(o.vao), vbo(o.vbo), ebo(o.ebo), indexCount(o.indexCount)
{
    o.vao = o.vbo = o.ebo = 0;
}

Shape::~Shape()
{
    if (!vao) return;
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteBuffers(1, &ebo);
}

void Shape::draw(Shader& shader)
{
    apply(shader);
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

Shape Shape::sphere(float maxAngle)
{
    std::vector<ShapeVertex> v;
    std::vector<unsigned int> idx;
    const int stacks = 20;
    for (int r = 0; r <= stacks; r++) {
        float phi = glm::radians(maxAngle) * r / stacks;        
        for (int c = 0; c <= SLICES; c++) {
            float th = glm::two_pi<float>() * c / SLICES;
            vec3 n(sin(phi) * cos(th), cos(phi), sin(phi) * sin(th));
            v.push_back({ 0.5f * n, n, { (float)c / SLICES, 1.0f - (float)r / stacks } });
        }
    }
    gridIndices(idx, 0, stacks, SLICES);
    return Shape(v, idx);
}

Shape Shape::cylinder(float top)
{
    std::vector<ShapeVertex> v;
    std::vector<unsigned int> idx;
    for (int r = 0; r <= 1; r++) {                              
        float radius = r == 0 ? 0.5f * top : 0.5f, y = r == 0 ? 0.5f : -0.5f;
        for (int c = 0; c <= SLICES; c++) {
            float th = glm::two_pi<float>() * c / SLICES;
            vec3 n = glm::normalize(vec3(cos(th), 0.5f * (1.0f - top), sin(th)));
            v.push_back({ { radius * cos(th), y, radius * sin(th) }, n, { (float)c / SLICES, 1.0f - r } });
        }
    }
    gridIndices(idx, 0, 1, SLICES);
    for (int cap = 0; cap < 2; cap++) {                           
        float y = cap == 0 ? 0.5f : -0.5f, radius = cap == 0 ? 0.5f * top : 0.5f;
        vec3 n(0, cap == 0 ? 1 : -1, 0);
        unsigned int centre = (unsigned int)v.size();
        v.push_back({ { 0, y, 0 }, n, { 0.5f, 0.5f } });
        for (int c = 0; c <= SLICES; c++) {
            float th = glm::two_pi<float>() * c / SLICES;
            v.push_back({ { radius * cos(th), y, radius * sin(th) }, n, { 0.5f + 0.5f * cos(th), 0.5f + 0.5f * sin(th) } });
        }
        for (int c = 0; c < SLICES; c++)
            idx.insert(idx.end(), { centre, centre + 1 + c, centre + 2 + c });
    }
    return Shape(v, idx);
}

Shape Shape::torus(float tube)
{
    std::vector<ShapeVertex> v;
    std::vector<unsigned int> idx;
    const int sides = 12;
    for (int i = 0; i <= SLICES; i++) {
        float a = glm::two_pi<float>() * i / SLICES;
        vec3 ring(cos(a), sin(a), 0);
        for (int j = 0; j <= sides; j++) {
            float b = glm::two_pi<float>() * j / sides;
            vec3 n = ring * std::cos(b) + vec3(0, 0, std::sin(b));
            v.push_back({ 0.5f * ring + tube * n, n, { (float)i / SLICES, (float)j / sides } });
        }
    }
    gridIndices(idx, 0, SLICES, sides);
    return Shape(v, idx);
}

Shape Shape::terrain(float size, int cells, const std::function<float(float, float)>& height)
{
    std::vector<ShapeVertex> v;
    std::vector<unsigned int> idx;
    float step = size / cells;
    for (int r = 0; r <= cells; r++)
        for (int c = 0; c <= cells; c++) {
            float x = -size / 2 + c * step, z = -size / 2 + r * step;
            vec3 n = glm::normalize(vec3(height(x - 0.3f, z) - height(x + 0.3f, z), 0.6f,
                                         height(x, z - 0.3f) - height(x, z + 0.3f)));
            v.push_back({ { x, height(x, z), z }, n, { x / size, z / size } });
        }
    gridIndices(idx, 0, cells, cells);
    return Shape(v, idx);
}
