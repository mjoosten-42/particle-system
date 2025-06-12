#include "Shader.hpp"

#include "glm/gtc/type_ptr.hpp"

Shader::Shader(int shader) : _shader(shader) {}

void Shader::use() const {
	glUseProgram(_shader);
}

void Shader::uniform(std::string_view name, int n) const {
	int location = glGetUniformLocation(_shader, name.data());

	glUniform1ui(location, n);
}

void Shader::uniform(std::string_view name, float f) const {
	int location = glGetUniformLocation(_shader, name.data());

	glUniform1f(location, f);
}

void Shader::uniform(std::string_view name, glm::vec2 &vec) const {
	int location = glGetUniformLocation(_shader, name.data());

	glUniform2f(location, vec.x, vec.y);
}

void Shader::uniform(std::string_view name, glm::vec3 &vec) const {
	int location = glGetUniformLocation(_shader, name.data());

	glUniform3f(location, vec.x, vec.y, vec.z);
}

void Shader::uniform(std::string_view name, glm::mat4 &mat) const {
	int location = glGetUniformLocation(_shader, name.data());

	glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(mat));
}
