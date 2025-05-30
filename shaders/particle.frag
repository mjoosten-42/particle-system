#version 460 core

struct Vertex {
	vec3 pos;
	vec3 vel;
};

in Vertex vertex;
in vec3 pos;
in float size;

out vec4 FragColor;

void main() {
	// vec3 color = normalize(vertex.pos - vec3(0.0)) + vec3(0.5);
	float distSqr = dot(vertex.pos, vertex.pos);
	float t = min(1.0, distSqr / 100.0);

	vec3 orange = vec3(0.8, 0.4, 0.2);
	vec3 red = vec3(1.0, 0.2, 0.2);

	vec3 color = mix(orange, red, t);

	if (length(gl_PointCoord * 2.0 - 1.0) > 1.0) {
		discard;
	}

	FragColor = vec4(color, 1.0);
}

