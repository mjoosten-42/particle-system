#version 460 core

struct Vertex {
	vec3 pos;
	vec3 vel;
};

in Vertex vertex;

out vec4 FragColor;

void main() {
	vec3 color = normalize(vertex.pos - vec3(0.0)) + vec3(0.5);

	FragColor = vec4(color, 1.0);
}

