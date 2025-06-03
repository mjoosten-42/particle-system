#version 460 core

struct Vertex {
	vec3 pos;
	vec3 vel;
};

layout(std430, binding = 0) buffer VertexBuffer {
    Vertex vertices[];
};

out Vertex vertex;
out vec3 pos;
out float size;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
	vertex = vertices[gl_VertexID];

	vec4 pos = vec4(vertex.pos, 1.0f);

	gl_Position = projection * view * pos;
	gl_PointSize = clamp(1.0 / gl_Position.z, 1.0f, 10.0f);

	pos = gl_Position;
	size = gl_PointSize;
}
