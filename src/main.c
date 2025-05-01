#define _GNU_SOURCE

#include "ps.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <unistd.h>

#define SIZEOF(array) (sizeof(array) / sizeof(*array))

#define WIDTH 1024
#define HEIGHT 1024

#define THREAD_SIZE 8
#define SIZE 64
#define PARTICLES (SIZE * SIZE * SIZE)

typedef struct {
	float x;
	float y;
	float z;
	float w;
} vec4;

typedef struct {
	float x[16];
} mat4;

typedef struct {
	vec4 pos;
	vec4 vel;
	vec4 acc;
} vertex;

int g_pause = 1;
int g_tick = 0;
mat4 g_view = { 0 };

mat4 mat4_identity() {
	mat4 m = { { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 } };

	return m;
}

int main(int argc, char **argv) {
	const char *name = (argc >= 1 ? basename(argv[0]) : "particle-system");
	GLFWwindow *window = init(name);
	int size = SIZE / THREAD_SIZE;

	if (!window) {
		return EXIT_FAILURE;
	}

	int initProgram = psCreateProgram(1, "shaders/init.comp");
	int computeProgram = psCreateProgram(1, "shaders/compute.comp");
	int shaderProgram = psCreateProgram(2, "shaders/vertex.vert", "shaders/fragment.frag");

	if (!initProgram || !computeProgram || !shaderProgram) {
		exit(EXIT_FAILURE);
	}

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
	glDispatchCompute(size, size, size);
	glMemoryBarrier(GL_ALL_BARRIER_BITS);
	glUseProgram(0);

	glBindVertexArray(0);

	// glPointSize(5.0);

	int width = WIDTH;
	int height = HEIGHT;

	double xpos = 0.0f;
	double ypos = 0.0f;

	double lastTime = glfwGetTime();
	double currentTime = glfwGetTime();

	g_view = mat4_identity();

	while (!glfwWindowShouldClose(window)) {
		currentTime = glfwGetTime();
		float delta = currentTime - lastTime;
		lastTime = currentTime;
		int fps = 1.0 / delta;
		int pause = g_pause;

		eprintf("Fps: %-8d\r", fps);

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
			glUniformMatrix4fv(glGetUniformLocation(computeProgram, "uView"), 1, 0, (const GLfloat *)&g_view);
			glDispatchCompute(size, size, size);
			glMemoryBarrier(GL_ALL_BARRIER_BITS);
		}

		glUseProgram(shaderProgram);
		glUniform2f(glGetUniformLocation(shaderProgram, "uMouse"), (float)xpos, (float)ypos);
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "uView"), 1, 0, (const GLfloat *)&g_view);
		glBindVertexArray(vao);
		glDrawArrays(GL_POINTS, 0, PARTICLES);

		glBindVertexArray(0);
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
	glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, 1);

    window = glfwCreateWindow(WIDTH, HEIGHT, program, NULL, NULL);

    if (!window) {
        glfwTerminate();
        return NULL;
    }

    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, key_callback);
    glfwSetScrollCallback(window, scroll_callback);
	glfwSwapInterval(0); // Watch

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
				printf("\n");
				break;
			case GLFW_KEY_P:
				g_pause = !g_pause;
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

void scroll_callback(GLFWwindow *window, double xoffset, double yoffset) {
	float change = yoffset / 10.0;

	g_view.x[0] *= (1.0 + change);
	g_view.x[5] *= (1.0 + change);
	g_view.x[10] *= (1.0 + change);
	
	(void)window;
	(void)xoffset;
}

