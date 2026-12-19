#include "tools/Polygon.h"

void Polygon::setup(const std::vector<glm::vec3>& v, const std::vector<glm::vec2>& t)
{
	// the normal of a flat polygon: cross product of two of its edges
	glm::vec3 normal = glm::normalize(glm::cross(v[1] - v[0], v[2] - v[0]));

	std::vector<float> data;
	for (size_t i = 0; i < v.size(); i++) {
		glm::vec2 uv = i < t.size() ? t[i] : glm::vec2(0.0f);
		data.insert(data.end(), { v[i].x, v[i].y, v[i].z, normal.x, normal.y, normal.z, uv.x, uv.y });
	}
	vertexCount = (int)v.size();

	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), GL_STATIC_DRAW);

	// position attribute
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	// normal attribute
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);
	// texture attribute
	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);
	glBindVertexArray(0);
}

Polygon::Polygon(std::vector<glm::vec3> v, glm::vec3 c)
{
	color = glm::vec4(c, 1.0f);
	setup(v, {});
}

PolygonWithTexture::PolygonWithTexture(std::vector<glm::vec3> v, std::vector<glm::vec2> t, glm::vec3 c)
{
	color = glm::vec4(c, 1.0f);
	setup(v, t);
}

PolygonWithTransparency::PolygonWithTransparency(std::vector<glm::vec3> v, glm::vec4 c)
{
	color = c;
	setup(v, {});
}

void Polygon::draw(Shader& shader)
{
	apply(shader);
	glBindVertexArray(VAO);
	glDrawArrays(GL_TRIANGLE_FAN, 0, vertexCount);
	glBindVertexArray(0);
}

void Polygon::deleteBuffers()
{
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
}
