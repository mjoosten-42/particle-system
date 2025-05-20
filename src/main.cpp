#include "ps.hpp"

#include <stdlib.h>
#include "Camera.hpp"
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

#define LOCAL 4
#define SIZE 100
#define PARTICLES (SIZE * SIZE * SIZE)

struct alignas(32) Vertex {
	glm::vec3 pos;
	glm::vec3 vel;
};

int g_pause = 1;

void place();

int main(int argc, char **argv) {
	Window window = Window();
	int size = SIZE / LOCAL;

	Camera camera = Camera(glm::vec3(0.0f, 0.0f, 3.0f));

	int shaderProgram = psCreateProgram(LOCAL, 2, "shaders/vertex.vert", "shaders/fragment.frag");
	int computeProgram = psCreateProgram(LOCAL, 1, "shaders/compute.comp");

	if (!computeProgram || !shaderProgram) {
		exit(EXIT_FAILURE);
	}

	glfwShowWindow(window);

	// eprintf("Particles: %d\n", PARTICLES);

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
	place();

	glBindVertexArray(0);

	int width = WIDTH;
	int height = HEIGHT;

	double xpos = 0.0f;
	double ypos = 0.0f;

	float currentTime = glfwGetTime();
	float lastTime = currentTime - 1.0f;

	// glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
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

		window.processInput();		
		window.camera.ratio = (float)width / (float)height;

		// Skipping worldToLocal since all point start in NDC
		glm::mat4 view = window.camera.getView();
		glm::mat4 projection = window.camera.getProjection();

		if (!g_pause) {
			// Convert mouse position into world position, assumings it's on a
			// plane the same direction as the screen, starting at 0, 0, 0
			glm::vec4 gravity = glm::vec4(xpos / (float)width * 2.0f - 1.0f, 1.0 - ypos / (float)height * 2.0f, -1.0f, 1.0f);

			gravity = glm::inverse(projection) * gravity;
			gravity = glm::vec4(gravity.x, gravity.y, -1.0f, 0.0f);
			gravity = glm::inverse(view) * gravity;

			glm::vec3 dir = glm::normalize(glm::vec3(gravity));
			glm::vec3 pos = glm::vec3(glm::inverse(view)[3]);

			float t = glm::dot(glm::vec3(0.0f) - pos, dir) / glm::dot(dir, dir);

			glm::vec3 attractor = pos + t * dir;
		
			physics.use();
			physics.uniform("deltaTime", delta);
			physics.uniform("attractor", attractor);
			glDispatchCompute(size, size, size);
			glMemoryBarrier(GL_ALL_BARRIER_BITS);
			glUseProgram(0);
		}

		glBindVertexArray(vao);
		drawing.use();
		drawing.uniform("view", view);
		drawing.uniform("projection", projection);
		glDrawArrays(GL_POINTS, 0, PARTICLES);
		glUseProgram(0);
		glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}

void place() {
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
