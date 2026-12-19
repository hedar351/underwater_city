#pragma once
#ifndef POLYGON_H
#define POLYGON_H

// Lecture class, with these fixes:
//  - real normals (the original sent the positions as normals, or none at all)
//  - objectColor is always a vec4
//  - the VBO is kept, so deleteBuffers() can free it
#include <vector>
#include "tools/Drawable.h"

class Polygon : public Drawable {
public:
	Polygon(std::vector<glm::vec3> v, glm::vec3 c);
	void draw(Shader& shader) override;
	void deleteBuffers();

protected:
	Polygon() = default;
	// data layout: position (3), normal (3), texture coordinates (2)
	void setup(const std::vector<glm::vec3>& v, const std::vector<glm::vec2>& t);
	GLuint VAO = 0, VBO = 0;
	int vertexCount = 0;
};

class PolygonWithTexture : public Polygon {
public:
	PolygonWithTexture(std::vector<glm::vec3> v, std::vector<glm::vec2> t, glm::vec3 c = glm::vec3(1.0f));
};

class PolygonWithTransparency : public Polygon {
public:
	PolygonWithTransparency(std::vector<glm::vec3> v, glm::vec4 c);
};

#endif // POLYGON_H
