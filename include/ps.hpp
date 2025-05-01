#ifndef PS_HPP
#define PS_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define eprintf(...) fprintf(stderr, __VA_ARGS__)

void error_callback(int error, const char* description);
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
void scroll_callback(GLFWwindow *window, double xoffset, double yoffset);

GLFWwindow *init(const char *program);

int psCreateProgram(int n, ...);
int psCreateShader(const char *file);
const char *filetobuf(const char *file);
int shadertype(const char *file);

#endif
