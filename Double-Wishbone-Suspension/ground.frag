#version 330 core

out vec4 fragColor;
in vec2 vPos;
in float depth;

uniform vec2 uOffset; // how far car has "travelled"
uniform float uCellSize; 

void main()
{
	vec2 coord = (vPos + uOffset) / uCellSize;

	// distance to nearest line measured in pixels
	vec2 g = abs(fract(coord - 0.5) - 0.5) / fwidth(coord);
	float line = 1.0 - min(min(g.x, g.y), 1.0);
	
	float fade = 1.0 - smoothstep(30.0, 100.0, length(vPos));

	vec4 ground = mix(vec4(0.75, 0.63, 0.70, 1), vec4(0.93, 0.44, 0.98, 1), 1 - depth);
	ground = mix(ground, vec4(0.18, 0.84, 0.86, 1), 1 - (vPos.y + 18) / 36);
	vec4 lineColor = vec4(vec3(1), 1);
	fragColor = mix(ground, lineColor, line*fade);
}