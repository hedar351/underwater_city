#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <learnopengl/shader_m.h>

class Drawable {
public:
	virtual ~Drawable() = default;
	virtual void transformation(glm::mat4 t) { model = t; }
	virtual void setColor(glm::vec4 c) { color = c; }
	virtual void setTexture(GLuint t) { texture = t; }
	virtual void draw(Shader& shader) = 0;

protected:
	void apply(Shader& shader)
	{
		shader.setVec4("objectColor", color);  
		shader.setMat4("model", model);
		if (texture) glBindTexture(GL_TEXTURE_2D, texture);
	}
	glm::mat4 model{ 1.0f };
	glm::vec4 color{ 1.0f };
	GLuint texture = 0;
};
