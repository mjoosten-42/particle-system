#version 460 core

struct Vertex {
	vec4 position;
	vec4 velocity;
	vec4 acceleration;
};

vec3 _distance(vec3 pos);
vec3 velocity(vec3 vel);
vec3 normal(vec3 pos);

out vec4 FragColor;

in Vertex vertex;

void main() {
	vec3 pos = vertex.position.xyz;
	vec3 vel = vertex.velocity.xyz;

	// vec3 color = velocity(vel);
	vec3 color = vec3(normal(pos).xy, 1.0f);

	FragColor = vec4(color, 1.0);
}

vec3 _distance(vec3 pos) {
	float ratio = distance(vec3(0.0), pos) / 10.0;
	
	return vec3(0.2, 1.0 - ratio, 1.0);
}

vec3 velocity(vec3 vel) {
	return normalize(vel);
}

vec3 normal(vec3 pos) {
	return normalize(pos - vec3(0.0)) + vec3(0.5);
}
