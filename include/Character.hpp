#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include <GLFW/glfw3.h>
#include <ft2build.h>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include FT_FREETYPE_H

class Character {
  public:
	GLuint	   id;
	glm::ivec2 size;
	glm::ivec2 bearing;
	int		   advance;

	Character(FT_Face face, char c);
};

#endif
