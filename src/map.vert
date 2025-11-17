#version 460 core

// Input vertex data, different for all executions of this shader.
// The position variable has attribute position 0
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;
layout(location = 2) in vec2 aTexCoord;

out vec3 vertexColor;
out vec2 texCoord;
// Add uniform variable for the transform matrix
uniform mat4 MVP;

void main(){

	
	// Apply the transform on the gl_Position => final position of each vertex
	gl_Position = MVP * vec4(aPos, 1.0);
	vertexColor = aColor;
    texCoord = aTexCoord;

}

