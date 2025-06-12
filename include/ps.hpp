#ifndef PS_HPP
#define PS_HPP

#include "Character.hpp"
#include "Shader.hpp"

#include <GLFW/glfw3.h>
#include <glad/glad.h>

#define eprintf(...) fprintf(stderr, __VA_ARGS__)

enum class Shape { square, disk, sphere, cube, size };
enum class Color { distance, normal, depth, size };

int	  psCreateProgram(int size, int n, ...);
int	  psCreateShader(const char *file, int size);
char *filetobuf(const char *file);
int	  shadertype(const char *file);
int	  editLocalSize(char *buf, int size);

void place(int start);
void renderText(Shader					   shader,
				std::string				   text,
				GLuint					   vbo,
				std::map<char, Character> &characters,
				glm::vec2				   start,
				float					   scale);
void onSizeChange(int change);

#endif
