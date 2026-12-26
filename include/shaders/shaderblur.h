#ifndef SHADER_BLUR_SELECTOR_H
#define SHADER_BLUR_SELECTOR_H

#include "shaderi.h"

class TEX;
class FramebufferI;
class VertexArrayScreenQuad;

class ShaderBlur : public ShaderI {
public:
	ShaderBlur(const std::string& vertPath, const std::string& fragPath);
	void render(const FramebufferI* const framebuffer, const VertexArrayScreenQuad& screenQuad, const TEX& sourceTexture, bool isX, float blurStandardDeviation) const;
};

#endif