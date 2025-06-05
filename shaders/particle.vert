#version 460 core

layout(std430, binding = 0) buffer positionBuffer {
    vec3 positions[];
};

out vec3 pos;
out float depth;

uniform mat4 projection;
uniform mat4 view;

void main() {
	pos = positions[gl_VertexID];

	gl_Position = projection * view * vec4(pos, 1.0);
	gl_PointSize = clamp(1.0 / gl_Position.z, 1.0, 10.0f);

	depth = (1.0 + gl_Position.z) / 2.0;
}
