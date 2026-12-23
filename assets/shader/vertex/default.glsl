#version 430 core


layout (std140, binding = 0) uniform Matrices {
	mat4 u_global;
	mat4 u_projection;
	mat4 u_view;
};

uniform mat4 transformation;

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 color;

out vec3 vertColor;


void main() {
	gl_Position = u_global * transformation * vec4(position, 1.0);
	vertColor = color;
}
