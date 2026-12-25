#ifndef SHADER_ATMOSPHERE_H
#define SHADER_ATMOSPHERE_H

#include "constants.h"
#include "shaders/shaderi.h"
#include "shadowmapper.h"

class VertexArrayScreenQuad;
class Noise;
class FramebufferI;
class FramebufferColour;
class TEX;

class ShaderAtmosphere : public ShaderI {
public:
	ShaderAtmosphere(const std::string& vertPath, const std::string& fragPath);
	void render(const FramebufferI* const framebuffer, const VertexArrayScreenQuad& screenQuad, const TEX& sourceSceneTexture, const FramebufferColour& geometryBuffer, const Noise& noiseTexture,
		const ShadowMapper<CascadeCount>& shadowMapperSun, const ShadowMapper<CascadeCount>& shadowMapperMoon, const glm::ivec2& debugFragPos) const;
};

#endif