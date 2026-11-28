#version 430 core

uniform mat4 projectionViewMatrix;

layout (location = 0) in mat4 modelMatrix;

void main() {
    gl_Position = transformation * modelMatrix;
}
