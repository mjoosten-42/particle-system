#ifndef SHADER_HPP
#define SHADER_HPP

#include "glm/vec2.hpp"
#include "glm/mat4.hpp"

class Shader {
	int _shader;

	public:
		Shader(int shader);

		void use();

		void uniform(float f);
};

#endif
