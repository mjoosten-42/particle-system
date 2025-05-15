#include "Window.hpp"
#include <iostream>
#include "glm/vec2.hpp"
#include "glm/vec3.hpp"
#include <algorithm>
#include "glm/geometric.hpp"
#include "glm/trigonometric.hpp"

extern int g_pause;

Window::Window(int width, int height, const char *title) {
	glfwSetErrorCallback(onError);

	if (!glfwInit()) {
		exit(EXIT_FAILURE);
	}

	glfwWindowHint(GLFW_VISIBLE, false);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, 1);

	_window = glfwCreateWindow(WIDTH, HEIGHT, "particle-system", NULL, NULL);
    
	if (!_window) {
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	glfwSetWindowUserPointer(_window, this);
	glfwMakeContextCurrent(_window);
    glfwSetKeyCallback(_window, onKey);
	glfwSetCursorPosCallback(_window, onCursor);
    glfwSetScrollCallback(_window, onScroll);
	
	int version = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

	if (!version) {
		std::cerr << "Failed to initialize OpenGL context\n";
		glfwTerminate();
        exit(EXIT_FAILURE);
    }

	glfwSwapInterval(0); // Disable vsync
	
	// std::cout << "GLFW " << glfwGetVersionString() << std::endl;
	// std::cout << "OpenGL " << glGetString(GL_VERSION) << std::endl;
}

Window::~Window() {
	glfwDestroyWindow(_window);
	glfwTerminate();
}

glm::vec2 Window::getMouse() const {
	double x;
	double y;

	glfwGetCursorPos(_window, &x, &y);

	return glm::vec2(x, y);
}

Window::operator GLFWwindow *() {
	return _window;
}

float Window::fov() {
	return _fov;
}

void Window::onError(int error, const char* description) {
	std::cerr << "GLFW: " << description << " (" << error << ")\n";
}

void Window::onKey(GLFWwindow* window, int key, int, int action, int ) {
	if (action == GLFW_PRESS) {
		switch (key) {
			case GLFW_KEY_ESCAPE:
				glfwSetWindowShouldClose(window, true);
				break;
			case GLFW_KEY_P:
				g_pause = !g_pause;
				break;
		}
	}

	if (action == GLFW_PRESS || action == GLFW_REPEAT) {
		switch (key) { }
	}
}

void Window::onCursor(GLFWwindow* window, double x, double y) { }

void Window::onScroll(GLFWwindow *window, double xoffset, double yoffset) {
	const float sensitivity = 3.0f;

	Window *self = static_cast<Window *>(glfwGetWindowUserPointer(window));

	float fov = self->_fov - (sensitivity * yoffset);

	self->_fov = std::clamp(fov, 0.0f, 180.0f);
}
