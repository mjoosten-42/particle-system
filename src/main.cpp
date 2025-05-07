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
#define SIZE 48
#define PARTICLES (SIZE * SIZE * SIZE)

class Vertex {
	glm::vec4 pos;
	glm::vec4 vel;
	glm::vec4 acc;
};

int g_pause = 1;

int main(int argc, char **argv) {
	Window window = Window();
	int size = SIZE / LOCAL;

	int initProgram = psCreateProgram(LOCAL, 1, "shaders/init.comp");
	int computeProgram = psCreateProgram(LOCAL, 1, "shaders/compute.comp");
	int shaderProgram = psCreateProgram(LOCAL, 2, "shaders/vertex.vert", "shaders/fragment.frag");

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

	float currentTime = glfwGetTime();
	float lastTime = currentTime - 1.0f;

	glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
	glEnable(GL_DEPTH_TEST);

	while (!glfwWindowShouldClose(window.get())) {
		currentTime = glfwGetTime();
		float delta = currentTime - lastTime;
		lastTime = currentTime;
		int fps = 1.0 / delta;

		// eprintf("Fps: %-8d\r", fps);
		glfwGetCursorPos(window.get(), &xpos, &ypos);
        glfwGetFramebufferSize(window.get(), &width, &height);
        glViewport(0, 0, width, height);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glm::mat4 model = glm::mat4(1.0f);
		glm::mat4 view = glm::mat4(1.0f);
		glm::mat4 projection = glm::mat4(1.0f);

		model = glm::rotate(model, glm::radians(0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
		view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
		projection = glm::perspective(glm::radians(window.fov()), (float)width / (float)height, 0.1f, 100.0f);
		
		if (!g_pause) {
			glUseProgram(computeProgram);
			glUniform1f(glGetUniformLocation(computeProgram, "uTime"), delta);
			glUniform2f(glGetUniformLocation(computeProgram, "uMouse"), (float)xpos, (float)ypos);
			glUniform2f(glGetUniformLocation(computeProgram, "uWindow"), (float)width, (float)height);
			glDispatchCompute(size, size, size);
			glMemoryBarrier(GL_ALL_BARRIER_BITS);
			glUseProgram(0);
		}

		glBindVertexArray(vao);
		glUseProgram(shaderProgram);
		glUniform2f(glGetUniformLocation(shaderProgram, "uMouse"), (float)xpos, (float)ypos);
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
		glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
		glDrawArrays(GL_POINTS, 0, PARTICLES);
		glUseProgram(0);
		glBindVertexArray(0);

        glfwSwapBuffers(window.get());
        glfwPollEvents();
    }
}

