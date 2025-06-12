#include "ps.hpp"

#include <assert.h>
#include <ctype.h>
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int psCreateProgram(int size, int n, ...) {
	int		program = glCreateProgram();
	int		success = 0;
	int		shaders[n];
	va_list ap;

	va_start(ap, n);

	for (int i = 0; i < n; i++) {
		int shader = psCreateShader(va_arg(ap, char *), size);

		if (!shader) {
			return 0;
		}

		glAttachShader(program, shader);
		shaders[i] = shader;
	}

	glLinkProgram(program);
	glGetProgramiv(program, GL_LINK_STATUS, &success);

	for (int i = 0; i < n; i++) {
		glDeleteShader(shaders[i]);
	}

	if (!success) {
		char log[512];

		glGetProgramInfoLog(program, sizeof(log), NULL, log);
		eprintf("glLinkProgram: %s\n", log);
		return 0;
	}

	return program;
}

int psCreateShader(const char *file, int size) {
	char *buf		 = filetobuf(file);
	int	  shaderType = shadertype(file);
	int	  success	 = 0;
	char  log[512];

	if (!buf || !shaderType) {
		return 0;
	}

	int shader = glCreateShader(shadertype(file));

	if (shaderType == GL_COMPUTE_SHADER) {
		editLocalSize(buf, size);
	}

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

char *filetobuf(const char *file) {
	FILE *fptr = fopen(file, "rb"); /* Open file for reading */

	if (!fptr) /* Return NULL on failure */ {
		eprintf("fopen: %s\n", strerror(errno));
		return NULL;
	}

	fseek(fptr, 0, SEEK_END); /* Seek to the end of the file */
	long length =
		ftell(fptr); /* Find out how many bytes into the file we are */
	char *buf =
		(char *)malloc(length + 1); /* Allocate a buffer for the entire length
									   of the file and a null terminator */
	fseek(fptr, 0, SEEK_SET);		/* Go back to the beginning of the file */
	fread(buf,
		  length,
		  1,
		  fptr);	 /* Read the contents of the file in to the buffer */
	fclose(fptr);	 /* Close the file */
	buf[length] = 0; /* Null terminator */

	return buf; /* Return the buffer */
}

int shadertype(const char *file) {
	const char *dot = strrchr(file, '.');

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

	eprintf("%s: unknown shader extension\n", file);

	return 0;
}

int editLocalSize(char *buf, int size) {
	char *line = strstr(buf, "local_size_");
	char *end  = strchr(line, '\n');

	assert(line);
	assert(end);
	assert(size > 0 && size < 10);

	for (; line < end; line++) {
		if (isdigit(*line)) {
			*line = '0' + size;
		}
	}

	return 0;
}
