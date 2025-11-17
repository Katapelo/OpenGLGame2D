#version 460 core

out vec4 fragCol;

in vec3 vertexColor;
in vec2 texCoord;

uniform sampler2D ourTexture;
// Output data



void main()
{
	// Output color from main
	fragCol = texture(ourTexture, texCoord) * vec4(vertexColor, 1.0);
}