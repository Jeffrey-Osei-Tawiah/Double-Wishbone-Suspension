#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;


out vec2 vPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
	vPos = vec2(aPos.x, aPos.z);
	gl_Position = projection * view * model * vec4(aPos, 1.0f);
}