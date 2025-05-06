#version 460 core

struct Vertex {
	vec4 position;
	vec4 velocity;
	vec4 acceleration;
};

layout(std430, binding = 0) buffer VertexBuffer {
    Vertex vertices[];
};

out vec3 pos;
out vec4 vel;
out vec4 acc;

uniform mat4 uView;
uniform mat4 uProjection;

void main() {
	Vertex v = vertices[gl_VertexID];

	pos = v.position.xyz;
	vel = v.velocity;
	acc = v.acceleration;

	gl_Position = vec4(pos, 1.0f) * uView;
}
