#version 430 core

uniform mat4 projectionViewMatrix;
uniform mat4 modelMatrix;

layout (location = 0) in vec3 translation;

void main() {
    gl_Position = projectionViewMatrix * modelMatrix * vec4(translation, 1.0);
}
