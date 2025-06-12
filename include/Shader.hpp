#ifndef SHADER_HPP
#define SHADER_HPP

#include "GLFW/glfw3.h"
#include "glad/glad.h"
#include "glm/mat4x4.hpp"
#include "glm/vec2.hpp"

#include <map>
#include <string>

class Shader {
	GLuint _shader;

  public:
	Shader(int shader);

	void use() const;

	void uniform(std::string_view name, int n) const;
	void uniform(std::string_view name, float f) const;
	void uniform(std::string_view name, glm::vec2 &vec) const;
	void uniform(std::string_view name, glm::vec3 &vec) const;
	void uniform(std::string_view name, glm::mat4 &mat) const;
};

#endif
