#version 450 core

layout (location = 0) in vec3 a_WorldPosition;
layout (location = 1) in vec2 a_LocalPosition;

out vec2 v_LocalPosition;

uniform mat4 u_MVP;

void main()
{
	gl_Position = u_MVP * vec4(a_WorldPosition, 1.0);
	v_LocalPosition = a_LocalPosition;
}