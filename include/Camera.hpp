#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/mat4x4.hpp>

class Camera {
	static const Camera _default;

	bool _orbit = false;
	bool _autoOrbit = false;

	glm::vec3 right() const;

	public:
		glm::vec3 pos;
		glm::vec3 front = glm::vec3(0.0f, 0.0f, -1.0f);
		glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

		float fov =  45.0f;
		float yaw = -90.0f;
		float pitch = 0.0f;
		float ratio = 1.0f;

		Camera(glm::vec3 pos = glm::vec3(0.0f, 0.0f, 3.0f));

		void update(float delta);

		bool orbit();
		bool autoOrbit();

		glm::mat4 getView();
		glm::mat4 getModel();
		glm::mat4 getProjection();

		void updateFront();
		void reset();
		void toggleOrbit();
		void toggleAutoOrbit();
};

#endif
