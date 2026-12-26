#ifndef SHADER_ADD_SELECTOR_H
#define SHADER_ADD_SELECTOR_H

#include "shaderi.h"

class TEX;
class FramebufferI;
class VertexArrayScreenQuad;

class ShaderAdd : public ShaderI {
public:
	ShaderAdd(const std::string& vertPath, const std::string& fragPath);
	void render(const FramebufferI* const framebuffer, const VertexArrayScreenQuad& screenQuad, const TEX& sourceTexture1, const TEX& sourceTexture2, float factor1, float factor2) const;
};

#endif