#include "ps.hpp"
#include <iostream>

#include <list>
#include <stdlib.h>
#include "Camera.hpp"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <fcntl.h>
#include <unistd.h>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <string>
#include "Window.hpp"
#include "Shader.hpp"
#include <cmath>
#include "Character.hpp"
#include <numeric>
#include "format.hpp"

// Why can't libraries be normal
#include <ft2build.h>
#include FT_FREETYPE_H

#define LOCAL 4
#define SIZE 30
#define PARTICLES (SIZE * SIZE * SIZE)
#define FPSWINDOW 60 // frames

struct alignas(32) Particle {
	glm::vec3 pos;
	glm::vec3 vel;
};

int g_pause = 1;
int g_gravity = 0;
int g_gravity_toggle = 0;
Shape shape = Shape::square;

void place();
void renderText(Shader shader, std::string text, GLuint vbo, std::map<char, Character> &characters, glm::vec2 start, float scale);

int main(int argc, char **argv) {
	Window window = Window();
	Camera camera = Camera(glm::vec3(0.0f, 0.0f, 3.0f));

	FT_Library ft;

	if (FT_Init_FreeType(&ft)) {
		eprintf("Failed to init freetype\n");
		exit(EXIT_FAILURE);
	}

	FT_Face face;

	if (FT_New_Face(ft, "/usr/share/fonts/truetype/freefont/FreeSansBold.ttf", 0, &face)) {
		eprintf("Failed to load FreeSans\n");
		exit(EXIT_FAILURE);
	}

	FT_Set_Pixel_Sizes(face, 0, 48);

	if (FT_Load_Char(face, 'X', FT_LOAD_RENDER)) {
		eprintf("Failed lo load 'X'\n");
		exit(EXIT_FAILURE);
	}

	std::map<char, Character> characters;

	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

	for (unsigned char c = 0; c < 128; c++) {
		characters.insert({ c, Character(face, c) });
	}

	FT_Done_Face(face);
	FT_Done_FreeType(ft);

	int shaderProgram = psCreateProgram(LOCAL, 2, "shaders/particle.vert", "shaders/particle.frag");
	int computeProgram = psCreateProgram(LOCAL, 1, "shaders/physics.comp");
	int textProgram = psCreateProgram(LOCAL, 2, "shaders/text.vert", "shaders/text.frag");

	if (!computeProgram || !shaderProgram || !textProgram) {
		exit(EXIT_FAILURE);
	}

	// eprintf("Particles: %d\n", PARTICLES);

	GLuint vao, vbo, ssbo;

	// Never unbound
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
	
	// Compute shader buffer
	glGenBuffers(1, &ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
	glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(Particle) * PARTICLES, NULL, GL_DYNAMIC_DRAW);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

	// Text rendering buffer
	glGenBuffers(1, &vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec4) * 4, NULL, GL_DYNAMIC_DRAW);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, sizeof(glm::vec4), 0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);

	// Run init shader once
	place();

	glfwShowWindow(window);

	int width = WIDTH;
	int height = HEIGHT;

	double xpos = 0.0f;
	double ypos = 0.0f;

	float currentTime = glfwGetTime();
	float lastTime = currentTime - 1.0f;

	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glEnable(GL_PROGRAM_POINT_SIZE);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_MULTISAMPLE);

	glPointSize(5.0);

	Shader drawing(shaderProgram);
	Shader physics(computeProgram);
	Shader text(textProgram);
		
	std::list<int> rollingFps(FPSWINDOW, 60);

	while (!glfwWindowShouldClose(window)) {
		int size = SIZE / LOCAL;

		currentTime = glfwGetTime();
		float delta = currentTime - lastTime;
		lastTime = currentTime;
		int fps = 1.0 / delta;

		// eprintf("Fps: %-8d\r", fps);
		glfwGetCursorPos(window, &xpos, &ypos);
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		window.camera.ratio = (float)width / (float)height;
		window.processInput(delta);		

		// Skipping worldToLocal since all point start in NDC
		glm::mat4 view = window.camera.getView();
		glm::mat4 projection = window.camera.getProjection();
	
		if (!g_pause) {
			// Convert mouse position into world position, assumings it's on a
			// plane with camera ray as normal, starting at 0, 0, 0
			glm::vec4 gravity = glm::vec4(xpos / (float)width * 2.0f - 1.0f, 1.0 - ypos / (float)height * 2.0f, -1.0f, 1.0f);

			gravity = glm::inverse(projection) * gravity;
			gravity = glm::vec4(gravity.x, gravity.y, -1.0f, 0.0f);
			gravity = glm::inverse(view) * gravity;

			glm::vec3 dir = glm::normalize(glm::vec3(gravity));
			glm::vec3 pos = glm::vec3(glm::inverse(view)[3]);

			float t = glm::dot(glm::vec3(0.0f) - pos, dir) / glm::dot(dir, dir);

			glm::vec3 body = pos + t * dir;
		
			physics.use();
			physics.uniform("deltaTime", delta);
			physics.uniform("enableGravity", g_gravity | g_gravity_toggle);
			physics.uniform("body", body);
			glDispatchCompute(size, size, size);
			glMemoryBarrier(GL_ALL_BARRIER_BITS);
		}

		glm::vec2 viewport = glm::vec2(width, height);

		drawing.use();
		drawing.uniform("view", view);
		drawing.uniform("projection", projection);
		drawing.uniform("viewport", viewport);
		glDrawArrays(GL_POINTS, 0, PARTICLES);

		rollingFps.push_back(fps);
		rollingFps.pop_front();

		int avg = std::accumulate(rollingFps.begin(), rollingFps.end(), 0, [](int sum, int fps) { return sum + fps; }) / FPSWINDOW;

		glm::mat4 textProjection = glm::ortho(0.0f, (float)width, 0.0f, (float)height);

		text.use();
		text.uniform("projection", textProjection);
		renderText(text, format("fps: {}", avg), vbo, characters, { 5.0f, height - 90.0f }, 1.0f);
		/*
		renderText(text, format("particles: {}", PARTICLES), vbo, characters, { 5.0f, height - 100.0f }, 1.0f);
		renderText(text, format("pause: P, enumerate shapes: C", PARTICLES), vbo, characters, { 5.0f, height - 150.0f }, 1.0f);
		renderText(text, format("movement: QWEASD", PARTICLES), vbo, characters, { 5.0f, height - 150.0f }, 1.0f);
		renderText(text, format("pause: P, shapes: C, reset: R", PARTICLES), vbo, characters, { 5.0f, height - 200.0f }, 1.0f);
		renderText(text, format("gravity (hold): Left mouse, (toggle): Right mouse", PARTICLES), vbo, characters, { 5.0f, height - 250.0f }, 1.0f);
		*/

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
	glUniform1ui(glGetUniformLocation(initProgram, "shape"), static_cast<GLuint>(shape));
	glDispatchCompute(size, size, size);
	glMemoryBarrier(GL_ALL_BARRIER_BITS);
}

void renderText(Shader shader, std::string text, GLuint vbo, std::map<char, Character> &characters, glm::vec2 start, float scale) {
	glActiveTexture(GL_TEXTURE0);

	for (auto c : text) {
		Character ch = characters.at(c);

		float x = start.x + ch.bearing.x * scale;
		float y = start.y - (ch.size.y - ch.bearing.y) * scale;

		float w = ch.size.x * scale;
		float h = ch.size.y * scale;

		glm::vec4 vertices[4] = {
			{ x, y, 0.0f, 1.0f },
			{ x, y + h, 0.0f, 0.0f },
			{ x + w, y, 1.0f, 1.0f },
			{ x + w, y + h, 1.0f, 0.0f },
		};

		glBindTexture(GL_TEXTURE_2D, ch.id);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

		start.x += (ch.advance / 64) * scale;
	}

	glBindTexture(GL_TEXTURE_2D, 0);
}
