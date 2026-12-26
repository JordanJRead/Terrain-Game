#version 430 core

#include "_headeruniformbuffers.glsl"

in vec2 uv;
out vec4 FragColour;

uniform sampler2D sceneSource;

float rgbToBrightness(vec3 rgb) {
	return dot(rgb, vec3(0.2126, 0.7152, 0.0722));
}

void main() {
	vec3 colour = texture(sceneSource, uv).rgb;
	float brightness = rgbToBrightness(colour);
	float threshold = perFrameInfo.bloomBrightnessThreshold;
	float falloff = artisticParams.bloomPercentageFalloff;
	float bottomThreshold = threshold * (1 - falloff);
	float value = clamp((brightness - bottomThreshold) / (threshold - bottomThreshold), 0, 1);

	FragColour = vec4(mix(vec3(0), colour, value), 1);
}