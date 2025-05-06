#include "ps.hpp"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <unistd.h>
#include "glm/vec4.hpp"
#include "glm/mat4x4.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <string>
#include "Window.hpp"

#define WIDTH 1024
#define HEIGHT 1024

#define LOCAL 8
#define SIZE 64
#define PARTICLES (SIZE * SIZE * SIZE)

class Vertex {
	glm::vec4 pos;
	glm::vec4 vel;
	glm::vec4 acc;
};

int g_pause = 1;
glm::mat4 g_view = glm::mat4(1.0);

int main(int argc, char **argv) {
	Window window = Window();

	int initProgram = psCreateProgram(1, "shaders/init.comp");
	int computeProgram = psCreateProgram(1, "shaders/compute.comp");
	int shaderProgram = psCreateProgram(2, "shaders/vertex.vert", "shaders/fragment.frag");

	if (!initProgram || !computeProgram || !shaderProgram) {
		exit(EXIT_FAILURE);
	}

	glfwShowWindow(window.get());

	eprintf("Particles: %d\n", PARTICLES);

	GLuint vao, ssbo;

	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	
	// Compute shader buffer
	glGenBuffers(1, &ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
	glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(Vertex) * PARTICLES, NULL, GL_STATIC_DRAW);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

	int size = SIZE / LOCAL;

	// Run init shader once
	glUseProgram(initProgram);
	glDispatchCompute(size, size, size);
	glMemoryBarrier(GL_ALL_BARRIER_BITS);
	glUseProgram(0);

	glBindVertexArray(0);

	int width = WIDTH;
	int height = HEIGHT;

	double xpos = 0.0f;
	double ypos = 0.0f;

	float lastTime = glfwGetTime();
	float currentTime = glfwGetTime();

	while (!glfwWindowShouldClose(window.get())) {
		currentTime = glfwGetTime();
		float delta = currentTime - lastTime;
		lastTime = currentTime;
		int fps = 1.0 / delta;

		eprintf("Fps: %-8d\r", fps);

		glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

		glfwGetCursorPos(window.get(), &xpos, &ypos);
        glfwGetFramebufferSize(window.get(), &width, &height);
        glViewport(0, 0, width, height);
        glClear(GL_COLOR_BUFFER_BIT);

		if (!g_pause) {
			glUseProgram(computeProgram);
			glUniform1f(glGetUniformLocation(computeProgram, "uTime"), delta);
			glUniform2f(glGetUniformLocation(computeProgram, "uMouse"), (float)xpos, (float)ypos);
			glUniform2f(glGetUniformLocation(computeProgram, "uWindow"), (float)width, (float)height);
			glUniformMatrix4fv(glGetUniformLocation(computeProgram, "uView"), 1, GL_FALSE, glm::value_ptr(g_view));
			glDispatchCompute(size, size, size);
			glMemoryBarrier(GL_ALL_BARRIER_BITS);
		}

		glUseProgram(shaderProgram);
		glUniform2f(glGetUniformLocation(shaderProgram, "uMouse"), (float)xpos, (float)ypos);
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "uView"), 1, GL_FALSE, glm::value_ptr(g_view));
		glBindVertexArray(vao);
		glDrawArrays(GL_POINTS, 0, PARTICLES);

		glBindVertexArray(0);
		glUseProgram(0);

        glfwSwapBuffers(window.get());
        glfwPollEvents();
    }
}

