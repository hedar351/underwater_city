#include "tools/Cube.h"

using namespace glm;

Cube::Cube(vec3 center, float edge, vec3 c)
{
	color = vec4(c, 1.0f);
	float h = edge / 2;
	std::vector<vec2> texcoords = { {0, 0}, {1, 0}, {1, 1}, {0, 1} };

	const vec3 corners[6][4] = {
		{ {-h,-h, h}, { h,-h, h}, { h, h, h}, {-h, h, h} },   // front
		{ { h,-h,-h}, {-h,-h,-h}, {-h, h,-h}, { h, h,-h} },   // back
		{ { h,-h, h}, { h,-h,-h}, { h, h,-h}, { h, h, h} },   // right
		{ {-h,-h,-h}, {-h,-h, h}, {-h, h, h}, {-h, h,-h} },   // left
		{ {-h, h, h}, { h, h, h}, { h, h,-h}, {-h, h,-h} },   // top
		{ {-h,-h,-h}, { h,-h,-h}, { h,-h, h}, {-h,-h, h} } }; // bottom

	for (auto& face : corners) {
		std::vector<vec3> v;
		for (vec3 p : face) v.push_back(center + p);
		faces.push_back(PolygonWithTexture(v, texcoords));
	}
}

Cube::~Cube()
{
	for (auto& face : faces) face.deleteBuffers();
}

void Cube::draw(Shader& shader)
{
	for (auto& face : faces) {
		face.transformation(model);
		face.setColor(color);
		face.setTexture(texture);
		face.draw(shader);
	}
}
