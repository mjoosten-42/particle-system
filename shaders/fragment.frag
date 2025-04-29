#version 460 core
out vec4 FragColor;

in vec3 pos;
uniform vec2 uMouse;
uniform vec2 uWindow;

void main() {
	FragColor = vec4(pos + vec3(0.5), 1.0);
}

