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
out vec3 vel;

uniform mat4 uView;
uniform mat4 uProjection;

void main() {
	Vertex v = vertices[gl_VertexID];

	pos = v.position.xyz;
	vel = v.velocity.xyz;

	gl_Position = vec4(pos, 1.0f) * uView;
}
