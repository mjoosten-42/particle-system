#include "Camera.hpp"

#include "format.hpp"

#include <cmath>
#include <glm/gtc/type_ptr.hpp>

const Camera Camera::_default = Camera();

Camera::Camera(glm::vec3 pos) : pos(pos) {}

glm::vec3 Camera::right() const {
	return glm::normalize(glm::cross(front, glm::vec3(0.0f, 1.0f, 0.0f)));
}

void Camera::update(float delta) {
	if (_orbit && _autoOrbit) {
		const float sens = 2.0f;

		// Lower speed to prevent crazy angular velocity
		float t = (cos(2.0f * glm::radians(std::abs(pitch))) + 1.0) / 2.0;

		pos += right() * sens * delta * t;

		updateFront();
	}
}

bool Camera::orbit() {
	return _orbit;
}

bool Camera::autoOrbit() {
	return _autoOrbit;
}

glm::mat4 Camera::getView() {
	return glm::lookAt(pos, pos + front, up);
}

glm::mat4 Camera::getModel() {
	return glm::rotate(
		glm::mat4(1.0f), glm::radians(0.0f), glm::vec3(0.0f, 0.0f, 1.0f));
}

glm::mat4 Camera::getProjection() {
	const float nearFar = 100.0f;

	return glm::perspective(
		glm::radians(fov), ratio, 1.0f / nearFar, 1.0f * nearFar);
}

void Camera::updateFront() {
	const glm::vec3 zero = { 0.0f, 0.0f, 0.0f };

	if (_orbit) {
		front = -glm::normalize(pos - zero);
		pitch = std::clamp<float>(glm::degrees(asin(front.y)), -85.0f, 85.0f);
		yaw	  = glm::degrees(atan2(front.z, front.x));
	} else {
		front = glm::normalize(
			glm::vec3(cos(glm::radians(yaw)) * cos(glm::radians(pitch)),
					  sin(glm::radians(pitch)),
					  sin(glm::radians(yaw)) * cos(glm::radians(pitch))));
	}

	up = -glm::normalize(glm::cross(front, right()));
}

void Camera::reset() {
	*this = _default;
}

void Camera::toggleOrbit() {
	_orbit = !_orbit;
	updateFront();
}

void Camera::toggleAutoOrbit() {
	_autoOrbit = !_autoOrbit;

	if (!_orbit) {
		toggleOrbit();
	}
}
