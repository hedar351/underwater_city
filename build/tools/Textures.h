#pragma once
#include <glad/glad.h>
#include <string>
#include <vector>

// loadTextures from the lecture Main.cpp
std::vector<GLuint> loadTextures(const std::vector<std::string>& paths,
                                 GLuint wrapOption = GL_REPEAT, GLuint filterOption = GL_LINEAR);
