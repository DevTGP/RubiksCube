#version 330

uniform mat4 transformation;

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 color;
layout (location = 2) in vec2 coord;

out vec3 vertColor;
out vec2 texCoord;

void main() {
    gl_Position = transformation * vec4(position, 1.0);
    vertColor = color;
    texCoord = coord;
}
