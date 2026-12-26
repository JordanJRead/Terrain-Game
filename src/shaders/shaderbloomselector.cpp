#include "shaders/shaderbloomselector.h"
#include "OpenGLObjects/TEX.h"
#include "vertexarrayscreenquad.h"

ShaderBloomSelector::ShaderBloomSelector(const std::string& vertPath, const std::string& fragPath) : ShaderI{ vertPath, fragPath } {
	use();
	setInt("sceneSource", 0);
}

void ShaderBloomSelector::render(const FramebufferI* const framebuffer, const VertexArrayScreenQuad& screenQuad, const TEX& sourceTexture) const {
	use();
	sourceTexture.bind(GL_TEXTURE_2D, 0);
	internalRender(framebuffer, screenQuad.getVertexArray(), false);
}