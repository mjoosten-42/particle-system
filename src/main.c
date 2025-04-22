#define _GNU_SOURCE

#include "ps.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#define SIZEOF(array) (sizeof(array) / sizeof(*array))
#define PARTICLES 25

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
		float x = (i % uRowSize - uRowSize / 2.0f + 0.5f);
		float y = (i / uRowSize - uColSize / 2.0f + 0.5f);

		vertices[i] = vertex_new(x / uRowSize, y / uColSize);
	}
}
	int shaderProgram = psCreateProgram(2, "shaders/vertex.vert", "shaders/fragment.frag");
	int computeProgram = psCreateProgram(1, "shaders/compute.comp");

	GLuint vao, vbo, ssbo;

	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	
	glGenBuffers(1, &vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
    
	// Position
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(*vertices), 0);
	glEnableVertexAttribArray(0);
	glBindVertexArray(0);

	// Compute shader buffer
	glGenBuffers(1, &ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
	glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(vertices), sizeof(*vertices), GL_DYNAMIC_STORAGE_BIT);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

	glUseProgram(shaderProgram);
	glPointSize(10.0f);

	int width = WIDTH;
	int height = HEIGHT;

	double xpos = 0.0f;
	double ypos = 0.0f;

	while (!glfwWindowShouldClose(window)) {
		int windowLocation = glGetUniformLocation(shaderProgram, "uWindow");
		int mouseLocation = glGetUniformLocation(shaderProgram, "uMouse");

		glfwGetCursorPos(window, &xpos, &ypos);
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glClear(GL_COLOR_BUFFER_BIT);
		
		glUniform2i(windowLocation, (float)width, (float)height);
		glUniform2f(mouseLocation, xpos, ypos);
		glUniform1i(glGetUniformLocation(shaderProgram, "uTime"), glfwGetTime());

		glBindVertexArray(vao);
		glDrawArrays(GL_POINTS, 0, SIZEOF(vertices));
		glBindVertexArray(0);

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
    eprintf("%s\n", description);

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

