#include "Character.hpp"

#include <GLFW/glfw3.h>
#include <glad/glad.h>

Character::Character(FT_Face face, char c) {
	if (FT_Load_Char(face, c, FT_LOAD_RENDER)) {
		throw std::exception();
	}

	FT_GlyphSlot glyph	= face->glyph;
	FT_Bitmap	 bitmap = glyph->bitmap;

	GLuint texture;

	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexImage2D(GL_TEXTURE_2D,
				 0,
				 GL_RED,
				 bitmap.width,
				 bitmap.rows,
				 0,
				 GL_RED,
				 GL_UNSIGNED_BYTE,
				 bitmap.buffer);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	id		= texture;
	size	= glm::ivec2(bitmap.width, bitmap.rows);
	bearing = glm::ivec2(glyph->bitmap_left, glyph->bitmap_top);
	advance = glyph->advance.x;
}
