#include "Window.hpp"
#include <iostream>
#include "glm/vec2.hpp"
#include "glm/vec3.hpp"
#include <algorithm>
#include "glm/geometric.hpp"
#include "glm/trigonometric.hpp"

extern int reset();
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

	camera.ratio = (float)WIDTH / (float)HEIGHT;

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

Window::operator GLFWwindow *() {
	return _window;
}

glm::vec2 Window::getMouse() const {
	double x;
	double y;

	glfwGetCursorPos(_window, &x, &y);

	return glm::vec2(x, y);
}

void Window::onError(int error, const char* description) {
	std::cerr << "GLFW: " << description << " (" << error << ")\n";
}

void Window::onKey(GLFWwindow* window, int key, int, int action, int) {
	Window *self = static_cast<Window *>(glfwGetWindowUserPointer(window));
	float cameraSpeed = 0.1f;

	if (action == GLFW_PRESS) {
		switch (key) {
			case GLFW_KEY_ESCAPE:
				glfwSetWindowShouldClose(window, true);
				break;
			case GLFW_KEY_P:
				g_pause = !g_pause;
				
				glfwSetInputMode(window, GLFW_CURSOR, g_pause ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
				break;
			case GLFW_KEY_R:
				reset();
				break;
		}
	}

	// TODO: deltatime
	if (action == GLFW_PRESS || action == GLFW_REPEAT) {
		switch (key) {
			case GLFW_KEY_W:
				self->camera.pos += self->camera.speed * self->camera.front;
				break;
			case GLFW_KEY_S:
				self->camera.pos -= self->camera.speed * self->camera.front;
				break;
			case GLFW_KEY_A:
				self->camera.pos -= glm::normalize(glm::cross(self->camera.front, self->camera.up)) * self->camera.speed;
				break;
			case GLFW_KEY_D:
				self->camera.pos += glm::normalize(glm::cross(self->camera.front, self->camera.up)) * self->camera.speed;
				break;
			case GLFW_KEY_Q:
				self->camera.pos -= self->camera.up * self->camera.speed;
				break;
			case GLFW_KEY_E:
				self->camera.pos += self->camera.up * self->camera.speed;
				break;
		}
	}
}

void Window::onCursor(GLFWwindow* window, double x, double y) {
	const float sensitivity = 0.02f;

	Window *self = static_cast<Window *>(glfwGetWindowUserPointer(window));

	glm::vec2 mouse = glm::vec2(x, y);

	if (self->_mouse.x == -1.0f) {
		self->_mouse = mouse;
		return;
	}

	glm::vec2 delta = (mouse - self->_mouse) * sensitivity;

	self->_mouse = mouse;

	if (g_pause) {
		self->camera.yaw += delta.x;
		self->camera.pitch = std::clamp(self->camera.pitch - delta.y, -89.0f, 89.0f);
		
		self->camera.front = glm::normalize(glm::vec3(
			cos(glm::radians(self->camera.yaw)) * cos(glm::radians(self->camera.pitch)),
			sin(glm::radians(self->camera.pitch)),
			sin(glm::radians(self->camera.yaw)) * cos(glm::radians(self->camera.pitch))
		));
	}
}

void Window::onScroll(GLFWwindow *window, double xoffset, double yoffset) {
	const float sensitivity = 3.0f;

	Window *self = static_cast<Window *>(glfwGetWindowUserPointer(window));

	float fov = self->camera.fov - (sensitivity * yoffset);

	self->camera.fov = std::clamp(fov, 15.0f, 90.0f);
}
