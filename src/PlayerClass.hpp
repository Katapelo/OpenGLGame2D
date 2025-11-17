#pragma once
#include "ObjectPrimitive.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>




class Player : public ObjectPrimitive
{
private:
	//glm::vec2 playerPosition;
	float spriteFrameTime = 0.0f;
	glm::vec3 playerPos = glm::vec3(0.0f);
	glm::vec3 playerBoxSize = glm::vec3(0.0f);
public:
	Player(const std::vector<GLfloat>& vertexData, const std::vector<GLuint> indiceData);
	~Player() override = default;
	void draw(GLuint textureIndex = 0, Action currentAction = Action::Idle, float deltaTime = 0) override;
	glm::vec3 getPlayerPos() const;
	glm::vec3 getPlayerBoxSize() const;
	void setPlayerBoxSize(glm::vec2 newBoxSize);
	void setPlayerPos(glm::vec2 newPos);
};