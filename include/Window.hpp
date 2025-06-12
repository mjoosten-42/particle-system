#ifndef WINDOW_HPP
#define WINDOW_HPP

#include "Camera.hpp"

#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <glm/vec2.hpp>

#define WIDTH 1920
#define HEIGHT 1080

class Window {
	GLFWwindow *_window;
	glm::vec2	_mouse = glm::vec2(-1.0f);
	Camera		_camera;

  private:
	static void onError(int, const char *);
	static void
	onKey(GLFWwindow *window, int key, int scancode, int action, int mods);
	static void onCursor(GLFWwindow *window, double x, double y);
	static void onScroll(GLFWwindow *window, double xoffset, double yoffset);
	static void
	onMouseButton(GLFWwindow *window, int button, int action, int mods);

  public:
	Window(int		   width  = WIDTH,
		   int		   height = HEIGHT,
		   const char *title  = "particle-system");
	~Window();

			operator GLFWwindow *();
	Camera &camera();
	void	processInput(float delta);
	float	fov();
};

#endif
