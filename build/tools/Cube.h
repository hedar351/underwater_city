#pragma once
#ifndef CUBE_H
#define CUBE_H

// Lecture class: a cube made of six polygons. Now each face has normals and texture coordinates.
#include <vector>
#include "tools/Polygon.h"

class Cube : public Drawable {
public:
	Cube(glm::vec3 center, float edge, glm::vec3 color);
	~Cube() override;
	Cube(const Cube&) = delete;
	Cube& operator=(const Cube&) = delete;

	void draw(Shader& shader) override;

private:
	std::vector<PolygonWithTexture> faces;
};

#endif // CUBE_H
