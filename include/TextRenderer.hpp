#ifndef TEXTRENDERER_HPP
#define TEXTRENDERER_HPP

#include "Character.hpp"
#include <map>
#include <string>

// Why can't libraries be normal
#include <ft2build.h>
#include FT_FREETYPE_H

class TextRenderer {
	const std::size_t _fontSize = 48;

	FT_Library _ft;
	FT_Face _face;
	std::map<char, Character> _characters;
	std::vector<std::string> _texts;

	TextRenderer(const std::string &font);

	// void _render();

	public:
		void begin();
		void end();
};

#endif
