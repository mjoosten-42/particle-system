#include "Camera.hpp"
#include <glm/gtc/type_ptr.hpp>

Camera::Camera(glm::vec3 pos): pos(pos) { }

glm::mat4 Camera::getView() {
	return glm::lookAt(pos, pos + front, up);
}

glm::mat4 Camera::getModel() {
	return  glm::mat4(1.0f);

	// No rotation
	// glm::rotate(model, glm::radians(0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
}

glm::mat4 Camera::getProjection() {
	const float nearFar = 100.0f;

	return glm::perspective(glm::radians(fov), ratio, 1.0f / nearFar, 1.0f * nearFar);
}
