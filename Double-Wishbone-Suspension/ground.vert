#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;


out vec2 vPos;
out float depth;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform float uTime;
uniform float uAmplitude;
const float wavelength = 5.0;
uniform float uSpeed;
const vec3 dir = vec3(0, 0, 1);

void main()
{
	vPos = vec2(aPos.x, aPos.z);
	float k = 6.28318 / wavelength;
    float y = uAmplitude * sin(k * (dot(aPos, dir) - uSpeed * uTime));

	if(uAmplitude != 0)
		depth = ((uAmplitude + y) / (2 *uAmplitude));
	else depth = 0;
	gl_Position = projection * view * model * vec4(aPos.x, y, aPos.z, 1.0f);
}