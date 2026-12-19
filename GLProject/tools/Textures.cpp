#include "tools/Textures.h"
#include <iostream>
#include "stb_image.h"

std::vector<GLuint> loadTextures(const std::vector<std::string>& paths, GLuint wrapOption, GLuint filterOption)
{
	std::vector<GLuint> textures;
	stbi_set_flip_vertically_on_load(true);

	for (const std::string& path : paths)
	{
		GLuint texture;
		glGenTextures(1, &texture);
		glBindTexture(GL_TEXTURE_2D, texture);
		// fix 1: the parameters are set after binding, so they belong to this texture
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapOption);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapOption);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filterOption);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filterOption);

		int width, height, nrChannels;
		// fix 2: always ask for 4 channels, so jpg and png both work
		unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 4);
		if (data)
		{
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
			glGenerateMipmap(GL_TEXTURE_2D);
		}
		else
			std::cout << "Failed to load texture: " << path << std::endl;
		stbi_image_free(data);

		textures.push_back(texture);
	}
	return textures;
}
