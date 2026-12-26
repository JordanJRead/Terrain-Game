#ifndef SHADER_BLOOM_SELECTOR_H
#define SHADER_BLOOM_SELECTOR_H

#include "shaderi.h"

class TEX;
class FramebufferI;
class VertexArrayScreenQuad;

class ShaderBloomSelector : public ShaderI {
public:
	ShaderBloomSelector(const std::string& vertPath, const std::string& fragPath);
	void render(const FramebufferI* const framebuffer, const VertexArrayScreenQuad& screenQuad, const TEX& sourceTexture) const;
};

#endif