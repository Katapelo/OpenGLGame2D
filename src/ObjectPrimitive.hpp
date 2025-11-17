#pragma once

#include <iostream>
#include <vector>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "shader.hpp"
#include "Dependencies/stb_image/stb_image.h"

enum class Action
{
	Idle,
	Moving,
	EnemyMoving,
	EnemyIdle,
	EnemyAttack
};

class ObjectPrimitive
{
protected:
	std::vector<GLuint> indices, textureIDs;
	std::vector<GLfloat> vertices;
	GLuint VAO, VBO, IBO, programID;
public:
	ObjectPrimitive(const std::vector<GLfloat>& vertexData, const std::vector<GLuint> indiceData);
	virtual ~ObjectPrimitive();
	void setupShaders(const char* vertexFilePath, const char* fragmentFilePath);
	void setupBuffersNoTextures();
	void SetupBuffersWithTextures();
	void LoadTextures(const char* texturePath);
	virtual void draw(GLuint textureIndex = 0, Action currentAction = Action::Idle, float deltaTime = 0);
	GLuint getVAO() const;
	GLuint getVBO() const;
	GLuint getIBO() const;
	GLuint getProgramID() const;
	GLint getindicesSize() const;
	GLint getverticesSize() const;
};