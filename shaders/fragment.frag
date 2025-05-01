#version 460 core
out vec4 FragColor;

in vec3 pos;
in vec3 vel;

void main() {
	vec3 color = vec3(1.0);

	float ratio = distance(vec3(0.0), pos) / 10.0;

	color.b = 0.2;
	color.g = 1.0 - ratio;

	FragColor = vec4(color, 1.0);
}

