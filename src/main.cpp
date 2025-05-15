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
#include "Shader.hpp"
#include <cmath>

#define WIDTH 1024
#define HEIGHT 1024

#define LOCAL 1
#define SIZE 48
#define PARTICLES (SIZE * SIZE * SIZE)

struct alignas(32) Vertex {
	glm::vec3 pos;
	glm::vec3 vel;
};

int g_pause = 1;

glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

float yaw = -90.0f;
float pitch = 0.0f;

void reset();

int main(int argc, char **argv) {
	Window window = Window();
	int size = SIZE / LOCAL;

	int shaderProgram = psCreateProgram(LOCAL, 2, "shaders/vertex.vert", "shaders/fragment.frag");
	int computeProgram = psCreateProgram(LOCAL, 1, "shaders/compute.comp");

	if (!computeProgram || !shaderProgram) {
		exit(EXIT_FAILURE);
	}

	glfwShowWindow(window);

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
	reset();

	glBindVertexArray(0);

	int width = WIDTH;
	int height = HEIGHT;

	double xpos = 0.0f;
	double ypos = 0.0f;

	float currentTime = glfwGetTime();
	float lastTime = currentTime - 1.0f;

	glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
	glEnable(GL_DEPTH_TEST);

	Shader drawing(shaderProgram);
	Shader physics(computeProgram);

	glfwSetInputMode(window, GLFW_CURSOR, g_pause ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);

	while (!glfwWindowShouldClose(window)) {
		currentTime = glfwGetTime();
		float delta = currentTime - lastTime;
		lastTime = currentTime;
		int fps = 1.0 / delta;

		// eprintf("Fps: %-8d\r", fps);
		glfwGetCursorPos(window, &xpos, &ypos);
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		glm::vec2 cursor = window.getMouse();
		glm::vec2 windowSize = glm::vec2(width, height);

		glm::mat4 view = glm::mat4(1.0f);
		glm::mat4 model = glm::mat4(1.0f);
		glm::mat4 projection = glm::mat4(1.0f);

		cameraFront = glm::normalize(glm::vec3(
			cos(glm::radians(yaw)) * cos(glm::radians(pitch)),
			sin(glm::radians(pitch)),
			sin(glm::radians(yaw)) * cos(glm::radians(pitch))
		));

		view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
		model = glm::rotate(model, glm::radians(0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
		projection = glm::perspective(glm::radians(window.fov()), (float)width / (float)height, 0.1f, 100.0f);
		
		if (!g_pause) {
			physics.use();
			physics.uniform("uTime", delta);
			physics.uniform("uMouse", cursor);
			physics.uniform("uWindow", windowSize);
			physics.uniform("projection", projection);
			glDispatchCompute(size, size, size);
			glMemoryBarrier(GL_ALL_BARRIER_BITS);
			glUseProgram(0);
		}

		glBindVertexArray(vao);
		drawing.use();
		drawing.uniform("uMouse", cursor);
		drawing.uniform("model", model);
		drawing.uniform("view", view);
		drawing.uniform("projection", projection);
		glDrawArrays(GL_POINTS, 0, PARTICLES);
		glUseProgram(0);
		glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void reset() {
	int initProgram = psCreateProgram(LOCAL, 1, "shaders/init.comp");
	int size = SIZE / LOCAL;

	if (!initProgram) {
		exit(EXIT_FAILURE);
	}
	
	glUseProgram(initProgram);
	glDispatchCompute(size, size, size);
	glMemoryBarrier(GL_ALL_BARRIER_BITS);
	glUseProgram(0);
}
