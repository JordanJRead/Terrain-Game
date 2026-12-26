#include "shaders/shaderadd.h"
#include "OpenGLObjects/TEX.h"
#include "vertexarrayscreenquad.h"

ShaderAdd::ShaderAdd(const std::string& vertPath, const std::string& fragPath) : ShaderI{ vertPath, fragPath } {
	use();
	setInt("source1", 0);
	setInt("source2", 1);
}

void ShaderAdd::render(const FramebufferI* const framebuffer, const VertexArrayScreenQuad& screenQuad, const TEX& sourceTexture1, const TEX& sourceTexture2, float factor1, float factor2) const {
	use();
	sourceTexture1.bind(GL_TEXTURE_2D, 0);
	sourceTexture2.bind(GL_TEXTURE_2D, 1);
	setFloat("factor1", factor1);
	setFloat("factor2", factor2);
	internalRender(framebuffer, screenQuad.getVertexArray(), false);
}