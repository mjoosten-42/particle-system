#include "ps.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <errno.h>

int psCreateProgram(int n, ...) {
	int program = glCreateProgram();
	int success = 0;
	int shaders[n];
	va_list ap;

	va_start(ap, n);

	for (int i = 0; i < n; i++) {
		int shader = psCreateShader(va_arg(ap, char *));

		if (!shader) {
			exit(EXIT_FAILURE);
		}

		glAttachShader(program, shader);
		shaders[i] = shader;
	}

	glLinkProgram(program);
	glGetProgramiv(program, GL_LINK_STATUS, &success);

	if (!success) {
		char log[512];

		glGetProgramInfoLog(program, sizeof(log), NULL, log);
		eprintf("glLinkProgram: %s\n", log);
		exit(EXIT_FAILURE);
	}

	for (int i = 0; i < n; i++) {
		glDeleteShader(shaders[i]);
	}

	return program;
}

int psCreateShader(const char *file) {
	const char *buf = filetobuf(file);
	int success = 0;
	char log[512];

	if (!buf) {
		return 0;
	}

	int shaderType = shadertype(file);

	if (!shaderType) {
		eprintf("%s: unknown shader extension\n", file);
		return 0;
	}

	int shader = glCreateShader(shadertype(file));

	glShaderSource(shader, 1, &buf, NULL);
	glCompileShader(shader);
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

	if (!success) {
		glGetShaderInfoLog(shader, sizeof(log), NULL, log);
		eprintf("%s: %s\n", file, log);
		return 0;
	}

	return shader;
}

// From Khronos
const char *filetobuf(const char *file) {
    FILE *fptr = fopen(file, "rb"); /* Open file for reading */

    if (!fptr) /* Return NULL on failure */ {
		eprintf("fopen: %s\n", strerror(errno));
		exit(EXIT_FAILURE);
	}

    fseek(fptr, 0, SEEK_END); /* Seek to the end of the file */
    long length = ftell(fptr); /* Find out how many bytes into the file we are */
    char *buf = malloc(length + 1); /* Allocate a buffer for the entire length of the file and a null terminator */
    fseek(fptr, 0, SEEK_SET); /* Go back to the beginning of the file */
    fread(buf, length, 1, fptr); /* Read the contents of the file in to the buffer */
    fclose(fptr); /* Close the file */
    buf[length] = 0; /* Null terminator */

    return buf; /* Return the buffer */
}

int shadertype(const char *file) {
	char *dot = strrchr(file, '.');

	if (!dot || dot == file) {
		return 0;
	}

	dot++;

	if (!strcmp(dot, "vert")) {
		return GL_VERTEX_SHADER;
	}
	
	if (!strcmp(dot, "frag")) {
		return GL_FRAGMENT_SHADER;
	}
	
	if (!strcmp(dot, "comp")) {
		return GL_COMPUTE_SHADER;
	}

	return 0;
}
