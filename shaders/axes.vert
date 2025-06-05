#version 460 core

out flat uint id;

uniform mat4 projection;
uniform mat4 view;

void main() {
	const float size = 1000.0;
	const vec3 endpoints[] = {
		vec3(-size,  0.0,  0.0),
		vec3( size,  0.0,  0.0),
		vec3( 0.0, -size,  0.0),
		vec3( 0.0,  size,  0.0),
		vec3( 0.0,  0.0, -size),
		vec3( 0.0,  0.0,  size),
	};

	gl_Position = projection * view * vec4(endpoints[gl_VertexID], 1.0);
	gl_PointSize = 1.0f;

	id = gl_VertexID / 2;
}
