#version 330

uniform sampler2D modulationColor;

in vec3 vertColor;
in vec2 texCoord;

out vec4 color;

void main() {
    if ((texCoord.x < 0.01) || (texCoord.x > 0.99) || (texCoord.y < 0.01) || (texCoord.y > 0.99)) {
        color = vec4(1.0);
    }
    else {
        color = vec4(vertColor, 1.0) * texture(modulationColor, texCoord);
    }
}