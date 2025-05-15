#ifndef PS_HPP
#define PS_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define eprintf(...) fprintf(stderr, __VA_ARGS__)

int psCreateProgram(int size, int n, ...);
int psCreateShader(const char *file, int size);
char *filetobuf(const char *file);
int shadertype(const char *file);
int editLocalSize(char *buf, int size);

#endif
