#version 430 core

#include "_headeruniformbuffers.glsl"

in vec2 uv;
out vec4 FragColour;

uniform sampler2D source1;
uniform sampler2D source2;
uniform float factor1;
uniform float factor2;

void main() {
	vec3 colour1 = texture(source1, uv).rgb * factor1;
	vec3 colour2 = texture(source2, uv).rgb * factor2;
	FragColour = vec4(colour1 + colour2, 1);
}