#include "Window.hpp"

#include "glm/geometric.hpp"
#include "glm/trigonometric.hpp"
#include "glm/vec2.hpp"
#include "glm/vec3.hpp"
#include "ps.hpp"

#include <algorithm>
#include <iostream>

extern void place();
extern void onParticleChange();

extern int	 g_debug;
extern int	 g_pause;
extern int	 g_gravity;
extern int	 size;
extern Shape shape;
extern bool	 g_line;
extern bool	 g_normals;
extern Color g_color;
extern bool	 g_orbitVel;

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

	_camera.ratio = (float)WIDTH / (float)HEIGHT;

	glfwSetWindowUserPointer(_window, this);
	glfwMakeContextCurrent(_window);
	glfwSetKeyCallback(_window, onKey);
	glfwSetCursorPosCallback(_window, onCursor);
	glfwSetScrollCallback(_window, onScroll);
	glfwSetMouseButtonCallback(_window, onMouseButton);
	glfwSetInputMode(_window,
					 GLFW_CURSOR,
					 !g_pause ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);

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

Camera &Window::camera() {
	return _camera;
}

void Window::processInput(float delta) {
	const float speed = 2.0f;

	if (glfwGetKey(this->_window, GLFW_KEY_W)) {
		_camera.pos += _camera.front * speed * delta;
	}

	if (glfwGetKey(this->_window, GLFW_KEY_S)) {
		_camera.pos -= _camera.front * speed * delta;
	}

	if (glfwGetKey(this->_window, GLFW_KEY_A)) {
		_camera.pos -= glm::normalize(glm::cross(_camera.front, _camera.up)) *
					   speed * delta;
	}

	if (glfwGetKey(this->_window, GLFW_KEY_D)) {
		_camera.pos += glm::normalize(glm::cross(_camera.front, _camera.up)) *
					   speed * delta;
	}

	if (glfwGetKey(this->_window, GLFW_KEY_Q)) {
		_camera.pos -= _camera.up * speed * delta;
	}

	if (glfwGetKey(this->_window, GLFW_KEY_E)) {
		_camera.pos += _camera.up * speed * delta;
	}

	_camera.updateFront();
}

void Window::onError(int error, const char *description) {
	std::cerr << "GLFW: " << description << " (" << error << ")\n";
}

void Window::onKey(GLFWwindow *window, int key, int, int action, int mods) {
	Window *self = static_cast<Window *>(glfwGetWindowUserPointer(window));

	if (action == GLFW_PRESS) {
		switch (key) {
			case GLFW_KEY_ESCAPE:
				glfwSetWindowShouldClose(window, true);
				break;
			case GLFW_KEY_C:
				g_color = static_cast<Color>((static_cast<int>(g_color) + 1) %
											 static_cast<int>(Color::size));
				break;
			case GLFW_KEY_L:
				g_line = !g_line;
				break;
			case GLFW_KEY_P:
				g_pause = !g_pause;
				glfwSetInputMode(window,
								 GLFW_CURSOR,
								 !g_pause ? GLFW_CURSOR_NORMAL :
											GLFW_CURSOR_DISABLED);
				break;
			case GLFW_KEY_R:
				place(0);
				self->camera().reset();
				break;
			case GLFW_KEY_T:
				self->camera().toggleAutoOrbit();
				break;
			case GLFW_KEY_Y:
				shape = static_cast<Shape>((static_cast<int>(shape) + 1) %
										   static_cast<int>(Shape::size));
				place(0);
				break;
			case GLFW_KEY_U:
				g_orbitVel = !g_orbitVel;
				break;
			case GLFW_KEY_O:
				self->camera().toggleOrbit();
				break;
			case GLFW_KEY_MINUS:
				onSizeChange(-1);
				break;
			case GLFW_KEY_EQUAL:
				onSizeChange(1);
				break;
			case GLFW_KEY_F3:
				g_debug = !g_debug;
				break;
		}
	}
}

void Window::onCursor(GLFWwindow *window, double x, double y) {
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
		self->camera().yaw += delta.x;
		self->camera().pitch =
			std::clamp(self->_camera.pitch - delta.y, -85.0f, 85.0f);

		if (self->camera().orbit()) {
			glm::vec3 right = glm::normalize(
				glm::cross(self->camera().front, glm::vec3(0.0f, 1.0f, 0.0f)));

			float sens = sensitivity * 5.0f;

			self->camera().pos += right * sens * delta.x;
			self->camera().pos -= self->camera().up * sens * delta.y;
		}

		self->camera().updateFront();
	}
}

void Window::onScroll(GLFWwindow *window, double xoffset, double yoffset) {
	const float sensitivity = 3.0f;

	Window *self = static_cast<Window *>(glfwGetWindowUserPointer(window));

	float fov = self->camera().fov - (sensitivity * yoffset);

	self->camera().fov = std::clamp(fov, 15.0f, 90.0f);
}

void Window::onMouseButton(GLFWwindow *window,
						   int		   button,
						   int		   action,
						   int		   mods) {
	if (action == GLFW_PRESS && button == GLFW_MOUSE_BUTTON_LEFT) {
		g_gravity = !g_gravity;
	}
}
