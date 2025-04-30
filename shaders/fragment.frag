#version 460 core
out vec4 FragColor;

in vec3 vel;

void main() {
	float len = sqrt(length(vel));
	vec3 color = vec3(len, 1.0 - len, 0.2);

	FragColor = vec4(color, 1.0);
}

