#version 450 core

in vec2 v_LocalPosition;

out vec4 o_Color;

uniform float u_Thickness;
uniform float u_Fade;

void main()
{
	float distance = 1.0 - length(v_LocalPosition);
	float alpha = smoothstep(0.0, u_Fade, distance);
	alpha *= smoothstep(u_Thickness + u_Fade, u_Thickness, distance);

	o_Color = vec4(1.0, 1.0, 1.0, alpha);
}
