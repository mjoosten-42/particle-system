#version 460 core

in vec2 texCoords;
out vec4 FragColor;

uniform sampler2D text;

void main() {
	FragColor = vec4(1.0, 1.0, 1.0, texture(text, texCoords).r);
}
