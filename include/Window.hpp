#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <memory>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/vec2.hpp>

#define WIDTH 1024
#define HEIGHT 1024

class Window {
	GLFWwindow *_window;
	float _fov = 45.0f;

	private:
		static void onError(int, const char *);
		static void onKey(GLFWwindow* window, int key, int scancode, int action, int mods);
		static void onCursor(GLFWwindow* window, double x, double y);
		static void onScroll(GLFWwindow *window, double xoffset, double yoffset);

	public:
		Window(int width = WIDTH, int height = HEIGHT, const char *title = "particle-system");
		~Window();

		operator GLFWwindow *();

		glm::vec2 getMouse() const;

		float fov();
};

#endif
