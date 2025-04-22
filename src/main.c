#define _GNU_SOURCE

#include "ps.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#define SIZEOF(array) (sizeof(array) / sizeof(*array))
#define PARTICLES 4

#define WIDTH 640
#define HEIGHT 480

typedef struct {
	float x;
	float y;
	float z;
} vec3;

typedef struct {
	vec3 pos;
} vertex;

vertex vertex_new(float x, float y) {
	vertex v = { 0 };

	v.pos.x = x;
	v.pos.y = y;

	return v;
}

int main(int argc, char **argv) {
	const char *name = (argc >= 1 ? basename(argv[0]) : "particle-system");
	GLFWwindow *window = init(name);

	if (!window) {
		return EXIT_FAILURE;
	}

	vertex vertices[PARTICLES] = { 0 };

	int rowSize = (int)ceil(sqrt(SIZEOF(vertices)));
	int colSize = (PARTICLES - 1) / rowSize + 1;

	for (int i = 0; i < PARTICLES; i++) {
		float x = (i % rowSize - rowSize / 2.0f + 0.5f);
		float y = (i / rowSize - colSize / 2.0f + 0.5f);

		vertices[i] = vertex_new(x / rowSize, y / colSize);
	i}

	int shaderProgram = psCreateProgram(2, "shaders/vertex.vert", "shaders/fragment.frag");
	int computeProgram = psCreateProgram(1, "shaders/compute.comp");

	GLuint vao, vbo, ssbo;

	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	
	glGenBuffers(1, &vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
    
	// Position
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(*vertices), 0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	// Compute shader buffer
	glGenBuffers(1, &ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
	glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_STORAGE_BIT);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 3, ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

	glPointSize(20.0f);

	int width = WIDTH;
	int height = HEIGHT;

	while (!glfwWindowShouldClose(window)) {
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glClear(GL_COLOR_BUFFER_BIT);

		glUniform2i(glGetUniformLocation(shaderProgram, "uWindow"), (float)width, (float)height);
		glUniform1i(glGetUniformLocation(shaderProgram, "uTime"), glfwGetTime());

		glUseProgram(shaderProgram);
		glBindVertexArray(vao);
		glDrawArrays(GL_POINTS, 0, PARTICLES);
		glBindVertexArray(0);
		glUseProgram(0);

		glUseProgram(computeProgram);
		glUseProgram(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
}

GLFWwindow *init(const char *program) {
    GLFWwindow* window = NULL;

	eprintf("GLFW %s\n", glfwGetVersionString());

    glfwSetErrorCallback(error_callback);

    if (!glfwInit()) {
        return NULL;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(WIDTH, HEIGHT, program, NULL, NULL);

    if (!window) {
        glfwTerminate();
        return NULL;
    }

    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, key_callback);

	int version = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

	if (!version) {
        eprintf("Failed to initialize OpenGL context\n");
		glfwTerminate();
        return NULL;
    }

    printf("OpenGL %s\n", glGetString(GL_VERSION));
	
	return window;
}

void error_callback(int error, const char* description) {
    eprintf("GLFW: %s\n", description);

	(void)error;
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GL_TRUE);
	}

	(void)scancode;
	(void)action;
	(void)mods;
}

