#include "Camera.hpp"
#include <glm/gtc/type_ptr.hpp>

const Camera Camera::_default = Camera();

Camera::Camera(glm::vec3 pos): pos(pos) { }

glm::mat4 Camera::getView() {
	return glm::lookAt(pos, pos + front, up);
}

glm::mat4 Camera::getModel() {
	return glm::rotate(glm::mat4(1.0f), glm::radians(0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
}

glm::mat4 Camera::getProjection() {
	const float nearFar = 100.0f;

	return glm::perspective(glm::radians(fov), ratio, 1.0f / nearFar, 1.0f * nearFar);
}

void Camera::reset() {
	*this = _default;
}
