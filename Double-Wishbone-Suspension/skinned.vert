#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 inTexCoords;
layout (location = 3) in uvec4 inSkinBones;
layout (location = 4) in vec4 inSkinWeights;


out vec2 TexCoords;
out vec3 fragNormal;
out vec3 fragWorldPos;

uniform mat4 uMatrixPalette[96];

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
	vec4 pos = vec4(aPos, 1.0);

	//skinned the position
	vec4 skinnedPos  = (pos * uMatrixPalette[inSkinBones.x]) * inSkinWeights.x;
	skinnedPos  += (uMatrixPalette[inSkinBones.y] * pos) * inSkinWeights.y;
	skinnedPos  += (uMatrixPalette[inSkinBones.z] * pos) * inSkinWeights.z;
	skinnedPos  += (uMatrixPalette[inSkinBones.w] * pos) * inSkinWeights.w;

	// Transform to world space
	skinnedPos =  model * skinnedPos;
	// Save WorldPosition
	fragWorldPos = skinnedPos.xyz;
	gl_Position = projection * view * skinnedPos;


	//Skin the vertex Normal
	vec4 skinnedNormal = vec4(aNormal, 0.0f);
	skinnedNormal = 
		inSkinWeights.x * (uMatrixPalette[inSkinBones.x] * skinnedNormal)
	+   inSkinWeights.y * (uMatrixPalette[inSkinBones.y] * skinnedNormal)
	+   inSkinWeights.z * (uMatrixPalette[inSkinBones.z] * skinnedNormal)
	+   inSkinWeights.w * (uMatrixPalette[inSkinBones.w] * skinnedNormal);

	// Transform normal into world space
	fragNormal = (model * skinnedNormal).xyz;

	// Pass along the texture coordinate to frag shader
	TexCoords = inTexCoords;
}