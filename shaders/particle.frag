#version 460 core

in vec3 pos;
in float depth;
out vec4 FragColor;

uniform vec3 body;
uniform vec3 cameraPos;
uniform uint colorMode;

float linePointDistance(vec3 p, vec3 q, vec3 r);

void main() {
	// Make round
	if (length(gl_PointCoord * 2.0 - 1.0) > 1.0) {
		discard;
	}

	vec3 color = vec3(1.0);

	switch (colorMode) {
		case 0:
			float d = linePointDistance(pos, cameraPos, body);
			float t = clamp(d, 0.0, 1.0);

			vec3 orange = vec3(0.8, 0.4, 0.0);
			vec3 red = vec3(1.0, 0.0, 0.0);

			color = mix(orange, red, t);
			break;
		case 1:
			color = pos - vec3(0.0);
			break;
		case 2:
			color = vec3(depth / 3.0);
			break;
	}

	FragColor = vec4(color, 1.0);
}

float linePointDistance(vec3 p, vec3 q, vec3 r) {
	float t = dot(r - q, q - p) / dot(r - q, r - q);

	return distance(p, (q - t * (r - q)));
}
