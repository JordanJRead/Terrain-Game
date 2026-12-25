#version 430 core

uniform sampler2D blueNoise;
layout(pixel_center_integer) in vec4 gl_FragCoord;

#include "_headeruniformbuffers.glsl"
#include "_headerscreenmarch.glsl"
#include "_headeratmosphere.glsl"

in vec2 texCoord;
out vec4 FragColour;

uniform sampler2D GBuffer_TerrainGroundWorldPos;
uniform sampler2D GBuffer_TerrainWorldPos;
uniform sampler2D GBuffer_TerrainNormal;
uniform sampler2D GBuffer_ShellProgressMountainDoesTexelExist;
uniform sampler2D GBuffer_WaterWorldPos;
uniform sampler2D GBuffer_WaterNormal;

uniform sampler2D sceneSource;
uniform ivec2 debugFragCoord;

vec3 fresnelColour(vec3 normal, vec3 direction) {
	float n = 1.333;
	float f0 = pow((n - 1) / (n + 1), 5.0);
	return vec3(f0 + (1 - f0) * pow(max(1 - dot(normal, direction), 0), 5.0));
}

void main() {
	vec3 cameraRayDir = vec3(
		perFrameInfo.tanHalfFOVX * (2 * texCoord.x - 1),
		perFrameInfo.tanHalfFOVY * (2 * texCoord.y - 1),
		-1
	);

	vec3 waterWorldPos = texture(GBuffer_WaterWorldPos, texCoord).xyz;
	vec3 terrainWorldPos = texture(GBuffer_TerrainWorldPos, texCoord).xyz;
	vec3 waterNormal = texture(GBuffer_WaterNormal, texCoord).xyz;
	vec3 terrainNormal = texture(GBuffer_TerrainNormal, texCoord).xyz;

	bool terrainExists = terrainNormal != vec3(0);
	bool waterExists = waterNormal != vec3(0);

	cameraRayDir = normalize(cameraRayDir);
	cameraRayDir = inverse(mat3(perFrameInfo.viewMatrix)) * cameraRayDir;
	
	vec3 starColour = getStarColour(cameraRayDir);

	vec3 skyColour = lightReceived(perFrameInfo.cameraPos, cameraRayDir, true, vec3(0), starColour);

	if (!terrainExists && !waterExists) {
		FragColour = vec4(skyColour, 1);
		return;
	}

	vec3 albedo = texture(sceneSource, texCoord).rgb;

	vec3 worldPos;
	vec3 normal;
	{
		if (!terrainExists) {
			worldPos = waterWorldPos;
			normal = waterNormal;
		}
		else if (!waterExists) {
			worldPos = terrainWorldPos;
			normal = terrainNormal;
		}
		else {
			// Both exist
			if (length(waterWorldPos - perFrameInfo.cameraPos) < length(terrainWorldPos - perFrameInfo.cameraPos)) {
				worldPos = waterWorldPos;
				normal = waterNormal;
			}
			else {
				worldPos = terrainWorldPos;
				normal = terrainNormal;
			}
		}
	}

	// Fog
	float distFromCamera = length(worldPos - perFrameInfo.cameraPos);
	float fogStart = artisticParams.maxViewDistance - artisticParams.fogEncroach;
	float fogStrength;

	if (distFromCamera < fogStart)
		fogStrength = 0;
	else if (distFromCamera > artisticParams.maxViewDistance)
		fogStrength = 1;
	else
		fogStrength = (distFromCamera - fogStart) / artisticParams.fogEncroach;
		
	FragColour = vec4(lightReceived(perFrameInfo.cameraPos, cameraRayDir, false, worldPos, albedo, normal, true) * (1 - fogStrength) + skyColour * fogStrength, 1);
}