#ifndef WINDOW_HPP
#define WINDOW_HPP

#include <memory>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define WIDTH 1024
#define HEIGHT 1024

class Window {
	GLFWwindow *_window;

	private:
		static void onError(int, const char *);
		static void onKey(GLFWwindow* window, int key, int scancode, int action, int mods);
		static void onScroll(GLFWwindow *window, double xoffset, double yoffset);

	public:
		Window(int width = WIDTH, int height = HEIGHT, const char *title = "particle-system");
		~Window();

		GLFWwindow *get();
};

#endif
