#version 460 core

out vec4 FragColor;

in vec3 ourColor;
in vec2 TexCoord;

uniform sampler2D ourTexture;


void main()
{
	// Output color from main
	FragColor = texture(ourTexture, TexCoord) * vec4(ourColor, 1.0);
}