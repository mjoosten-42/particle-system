#include "TextRenderer.hpp"

TextRenderer::TextRenderer(const std::string &font) {
	if (FT_Init_FreeType(&_ft)) {
		throw std::exception();
	}

	if (FT_New_Face(_ft, font.c_str(), 0, &_face)) {
		throw std::exception();
	}
	
	FT_Set_Pixel_Sizes(_face, 0, _fontSize);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	
	for (unsigned char c = 32; c < 128; c++) {
		_characters.insert({ c, Character(_face, c) });
	}
	
	FT_Done_Face(_face);
	FT_Done_FreeType(_ft);
}

void _render() {
	//std::size_t count = std::accumulate(
}

void TextRenderer::begin() { }

void TextRenderer::end() {
	_render();
	_texts.clear();
}
