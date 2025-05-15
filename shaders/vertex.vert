#version 460 core

struct Vertex {
	vec3 position;
	vec3 velocity;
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

	vec4 pos = vec4(vertex.position, 1.0f);

	gl_Position = projection * view * model * pos;
}
