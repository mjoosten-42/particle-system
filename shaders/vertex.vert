#version 460 core

struct Vertex {
	vec3 pos;
	vec3 vel;
};

layout(std430, binding = 0) buffer VertexBuffer {
    Vertex vertices[];
};

out Vertex vertex;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
	vertex = vertices[gl_VertexID];

	vec4 pos = vec4(vertex.pos, 1.0f);

	gl_Position = projection * view * pos;
}
