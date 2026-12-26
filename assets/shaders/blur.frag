#version 430 core

#include "_headeruniformbuffers.glsl"

in vec2 uv;
out vec4 FragColour;

uniform sampler2D source;
uniform bool isX;
uniform float standardDeviation;

const float PI = 3.141592653589793;

float getWeight(int offset) {
	return (exp(-offset * offset / 2 / standardDeviation / standardDeviation)) / (standardDeviation * sqrt(2 * PI));
}

void main() {
	int halfWidth = int(ceil(3 * standardDeviation));

	vec3 resultColour = vec3(0);
	float totalWeight = 0;
	vec2 texelOffset;
	
	{
  		vec2 sourceDimensions = vec2(textureSize(source, 0));
		texelOffset.x = isX ? 1.0 / sourceDimensions.x : 0;
		texelOffset.y = isX ? 0 : 1.0 / sourceDimensions.y;
	}

	for (int i = - halfWidth; i <= halfWidth; i++) {
		vec2 currentUV = uv + i * texelOffset;
		if (currentUV.x < 0 || currentUV.x > 1) {
			continue;
		}
		
		float weight = getWeight(i);
		resultColour += weight * texture(source, currentUV).rgb;
		totalWeight += weight;
	}

	FragColour = vec4(resultColour / totalWeight, 1);
}