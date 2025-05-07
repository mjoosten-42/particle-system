#version 460 core

struct Vertex {
	vec4 position;
	vec4 velocity;
	vec4 acceleration;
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

	vec4 pos = vec4(vertex.position.xyz, 1.0f);

	gl_Position = projection * view * model * pos;
}
