#define _GNU_SOURCE

#include "ps.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <unistd.h>

#define SIZEOF(array) (sizeof(array) / sizeof(*array))

#define WIDTH 1920
#define HEIGHT 1080

#define PARTICLES (1 << 14)

typedef struct {
	float x;
	float y;
	float z;
	float w;
} vec4;

typedef struct {
	vec4 pos;
	vec4 vel;
	vec4 acc;
} vertex;

int g_pause = 1;
int g_tick = 0;
int g_freeze = 0;

int main(int argc, char **argv) {
	const char *name = (argc >= 1 ? basename(argv[0]) : "particle-system");
	GLFWwindow *window = init(name);

	if (!window) {
		return EXIT_FAILURE;
	}

	int initProgram = psCreateProgram(1, "shaders/init.comp");
	int computeProgram = psCreateProgram(1, "shaders/compute.comp");
	int shaderProgram = psCreateProgram(2, "shaders/vertex.vert", "shaders/fragment.frag");

	if (!initProgram || !computeProgram || !shaderProgram) {
		exit(EXIT_FAILURE);
	}

	int rowSize = (int)sqrt(PARTICLES);
	int colSize = (PARTICLES - 1) / rowSize + 1;

	GLuint vao, ssbo;

	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	
	// Compute shader buffer
	glGenBuffers(1, &ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
	glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(vertex) * PARTICLES, NULL, GL_STATIC_DRAW);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

	// Run init shader once
	glUseProgram(initProgram);
	glUniform1i(glGetUniformLocation(initProgram, "uRowSize"), rowSize);
	glUniform1i(glGetUniformLocation(initProgram, "uColSize"), colSize);
	glDispatchCompute(PARTICLES, 1, 1);
	glMemoryBarrier(GL_ALL_BARRIER_BITS);
	glUseProgram(0);

	glBindVertexArray(0);

	glPointSize(2.0);

	int width = WIDTH;
	int height = HEIGHT;

	double xpos = 0.0f;
	double ypos = 0.0f;

	double lastTime = glfwGetTime();
	double currentTime = glfwGetTime();

	while (!glfwWindowShouldClose(window)) {
		currentTime = glfwGetTime();
		float delta = currentTime - lastTime;
		lastTime = currentTime;
		// int fps = 1.0 / delta;
		int pause = g_pause;

		if (g_tick) {
			g_tick--;
			pause = 0;
		}

		glfwGetCursorPos(window, &xpos, &ypos);
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glClear(GL_COLOR_BUFFER_BIT);

		if (!pause) {
			glUseProgram(computeProgram);
			glUniform1f(glGetUniformLocation(computeProgram, "uTime"), delta);
			glUniform2f(glGetUniformLocation(computeProgram, "uMouse"), (float)xpos, (float)ypos);
			glUniform2f(glGetUniformLocation(computeProgram, "uWindow"), (float)width, (float)height);
			glUniform1i(glGetUniformLocation(computeProgram, "uFreeze"), g_freeze);
			glDispatchCompute(PARTICLES, 1, 1);
			glMemoryBarrier(GL_ALL_BARRIER_BITS);
		}

		glUseProgram(shaderProgram);
		glUniform2f(glGetUniformLocation(shaderProgram, "uMouse"), (float)xpos, (float)ypos);
		glBindVertexArray(vao);
		glDrawArrays(GL_POINTS, 0, PARTICLES);

		glBindVertexArray(0);
		glUseProgram(0);

		g_freeze = 0;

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
	glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, 1);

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
    eprintf("GLFW: %s (%d)\n", description, error);
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	if (action == GLFW_PRESS) {
		switch (key) {
			case GLFW_KEY_ESCAPE:
				glfwSetWindowShouldClose(window, GL_TRUE);
				break;
			case GLFW_KEY_P:
				g_pause = !g_pause;
				break;
			case GLFW_KEY_F:
				g_freeze = 1;
				break;
		}
	}

	if (action == GLFW_PRESS || action == GLFW_REPEAT) {
		switch (key) {
			case GLFW_KEY_T:
				g_tick++;
				break;
		}
	}

	(void)scancode;
	(void)action;
	(void)mods;
}

