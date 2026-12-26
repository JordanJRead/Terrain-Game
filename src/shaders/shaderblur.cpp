#include "shaders/shaderblur.h"
#include "OpenGLObjects/TEX.h"
#include "vertexarrayscreenquad.h"

ShaderBlur::ShaderBlur(const std::string& vertPath, const std::string& fragPath) : ShaderI{ vertPath, fragPath } {
	use();
	setInt("source", 0);
}

void ShaderBlur::render(const FramebufferI* const framebuffer, const VertexArrayScreenQuad& screenQuad, const TEX& sourceTexture, bool isX, float blurStandardDeviation) const {
	use();
	sourceTexture.bind(GL_TEXTURE_2D, 0);
	setBool("isX", isX);
	setFloat("standardDeviation", blurStandardDeviation);
	internalRender(framebuffer, screenQuad.getVertexArray(), false);
}