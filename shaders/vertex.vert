#version 460 core

struct Vertex {
	vec4 position;
	vec4 velocity;
	vec4 acceleration;
};

layout(std430, binding = 0) buffer VertexBuffer {
    Vertex vertices[];
};

out vec3 vel;

uniform mat4 uView;

void main() {
	Vertex v = vertices[gl_VertexID];
	vec4 pos = v.position;

	pos *= uView;

	vel = v.velocity.xyz;

	gl_Position = vec4(pos.xyz, 1.0f);
}
