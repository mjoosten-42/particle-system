#version 460 core

in flat uint id;
out vec4 FragColor;

void main() {
	vec3 color = vec3(0.0);

	color[id] = 1.0;

	FragColor = vec4(color, 1.0);
}
