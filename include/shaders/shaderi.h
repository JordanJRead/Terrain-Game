#ifndef SHADER_H
#define SHADER_H

#include <string>
#include <glad/glad.h>
#include "glm/glm.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <vector>
#include <string_view>

class FramebufferI;
class VertexArray;

class ShaderI {
public:
	ShaderI(const ShaderI&) = delete;
	ShaderI(ShaderI&&) = delete;
	ShaderI& operator=(const ShaderI&) = delete;
	ShaderI& operator=(ShaderI&&) = delete;
	~ShaderI() { glDeleteProgram(mID); }

	ShaderI(const std::string& vertPath, const std::string& fragPath);

protected:
	unsigned int mID;

	void internalRender(const FramebufferI* const framebuffer, const VertexArray& vertexArray, bool depth, int instanceCount = -1, GLenum mode = GL_TRIANGLES) const;

	void use() const { glUseProgram(mID); }
	void setMatrix4(std::string_view name, const glm::mat4& mat4) const {
		glUniformMatrix4fv(glGetUniformLocation(mID, name.data()), 1, false, glm::value_ptr(mat4));
	}
	void setVector3(std::string_view name, const glm::vec3& v) const {
		glUniform3fv(glGetUniformLocation(mID, name.data()), 1, glm::value_ptr(v));
	}
	void setVector2(std::string_view name, const glm::vec2& v) const {
		glUniform2fv(glGetUniformLocation(mID, name.data()), 1, glm::value_ptr(v));
	}
	void setIVector2(std::string_view name, const glm::ivec2& v) const {
		glUniform2iv(glGetUniformLocation(mID, name.data()), 1, glm::value_ptr(v));
	}
	void setFloat(std::string_view name, float f) const {
		auto location = glGetUniformLocation(mID, name.data());
		glUniform1f(location, f);
	}
	void setUInt(std::string_view name, unsigned int n) const {
		glUniform1ui(glGetUniformLocation(mID, name.data()), n);
	}
	void setInt(std::string_view name, int n) const {
		glUniform1i(glGetUniformLocation(mID, name.data()), n);
	}
	void setBool(std::string_view name, bool b) const {
		glUniform1i(glGetUniformLocation(mID, name.data()), (int)b);
	}
};

#endif