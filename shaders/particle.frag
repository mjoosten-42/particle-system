#version 460 core

struct Vertex {
	vec3 pos;
	vec3 vel;
};

in Vertex vertex;

out vec4 FragColor;

void main() {
	float distSqr = dot(vertex.pos, vertex.pos);
	float t = min(1.0, distSqr / 10.0);

	vec3 orange = vec3(0.8, 0.4, 0.2);
	vec3 red = vec3(1.0, 0.2, 0.2);

	vec3 color = mix(orange, red, t);

	FragColor = vec4(color, 1.0);
}

