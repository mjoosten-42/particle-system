#version 460 core

struct Vertex {
	vec4 position;
};

layout(std430, binding = 3) buffer VertexBuffer {
    Vertex vertices[];
};

out vec4 pos;

void main() {
	pos = vertices[gl_VertexID].position;

	gl_Position = pos;
}
