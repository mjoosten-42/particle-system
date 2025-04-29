#version 460 core

struct Vertex {
	vec3 position;
	vec3 velocity;
	vec3 acceleration;
};

layout(std430, binding = 0) buffer VertexBuffer {
    Vertex vertices[];
};

out vec3 pos;

void main() {
	pos = vertices[gl_VertexID].position;

	gl_Position = vec4(pos, 1.0f);
}
