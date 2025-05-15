#version 460 core

struct Vertex {
	vec3 position;
	vec3 velocity;
};

vec3 _distance(vec3 pos);
vec3 velocity(vec3 vel);
vec3 normal(vec3 pos);

out vec4 FragColor;

in Vertex vertex;

void main() {
	vec3 color = normal(vertex.position);

	FragColor = vec4(color, 1.0);
}

vec3 _distance(vec3 pos) {
	float ratio = distance(vec3(0.0), pos) / 10.0;
	
	return vec3(0.2, clamp(1.0 - ratio, 0.2, 1.0), 1.0);
}

vec3 normal(vec3 pos) {
	return normalize(pos - vec3(0.0)) + vec3(0.5);
}
