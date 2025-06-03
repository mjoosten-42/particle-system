#include "Window.hpp"
#include <iostream>
#include "glm/vec2.hpp"
#include "glm/vec3.hpp"
#include <algorithm>
#include "glm/geometric.hpp"
#include "glm/trigonometric.hpp"
#include "ps.hpp"

extern int g_debug;
extern int place();
extern int g_pause;
extern int g_gravity;
extern int g_gravity_toggle;
extern Shape shape;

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
	glfwWindowHint(GLFW_SAMPLES, 4);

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
    glfwSetMouseButtonCallback(_window, onMouseButton);
	glfwSetInputMode(_window, GLFW_CURSOR, !g_pause ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);
	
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

void Window::processInput(float delta) {
	const float speed = 2.0f;

	if (glfwGetKey(this->_window, GLFW_KEY_W)) {
		camera.pos += camera.front * speed * delta;
	}

	if (glfwGetKey(this->_window, GLFW_KEY_S)) {
		camera.pos -= camera.front * speed * delta;
	}

	if (glfwGetKey(this->_window, GLFW_KEY_A)) {
		camera.pos -= glm::normalize(glm::cross(camera.front, camera.up)) * speed * delta;
	}

	if (glfwGetKey(this->_window, GLFW_KEY_D)) {
		camera.pos += glm::normalize(glm::cross(camera.front, camera.up)) * speed * delta;
	}

	if (glfwGetKey(this->_window, GLFW_KEY_Q)) {
		camera.pos -= camera.up * speed * delta;
	}

	if (glfwGetKey(this->_window, GLFW_KEY_E)) {
		camera.pos += camera.up * speed * delta;
	}
}

void Window::onError(int error, const char* description) {
	std::cerr << "GLFW: " << description << " (" << error << ")\n";
}

void Window::onKey(GLFWwindow* window, int key, int, int action, int) {
	Window *self = static_cast<Window *>(glfwGetWindowUserPointer(window));

	if (action == GLFW_PRESS) {
		switch (key) {
			case GLFW_KEY_ESCAPE:
				glfwSetWindowShouldClose(window, true);
				break;
			case GLFW_KEY_P:
				g_pause = !g_pause;
				glfwSetInputMode(self->_window, GLFW_CURSOR, !g_pause ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);
				break;
			case GLFW_KEY_R:
				place();
				self->camera.reset();
				break;
			case GLFW_KEY_C:
				shape = static_cast<Shape>((static_cast<int>(shape) + 1) % static_cast<int>(Shape::size));
				place();
				break;
			case GLFW_KEY_F3:
				g_debug = !g_debug;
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

void Window::onMouseButton(GLFWwindow *window, int button, int action, int mods) {
	if (action == GLFW_PRESS) {
		switch (button) {
			case GLFW_MOUSE_BUTTON_LEFT:
				g_gravity = 1;
				break;
			case GLFW_MOUSE_BUTTON_RIGHT:
				g_gravity_toggle = !g_gravity_toggle;
				break;
		}
	}

	if (action == GLFW_RELEASE) {
		switch (button) {
			case GLFW_MOUSE_BUTTON_LEFT:
				g_gravity = 0;
				break;
		}
	}
}
