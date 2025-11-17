#version 460 core

layout (location = 0) in vec3 aPos;

uniform mat4 MVPbox;

void main() {
    gl_Position = MVPbox * vec4(aPos, 1.0);
}