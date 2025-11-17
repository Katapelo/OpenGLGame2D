#include "CollisionBox.hpp"

CollisionBox::CollisionBox(const std::vector<GLfloat>& vertexData, const std::vector<GLuint> indiceData) : ObjectPrimitive(vertexData, indiceData),
							boxPos(glm::vec3(0.0f)), boxSize(glm::vec3(1.0f, 1.0f, 0.0f)), model(glm::mat4(1.0f))
{
	setupBuffersNoTextures();
	LoadShaders("box.vert", "box.frag");
}
glm::vec3 CollisionBox::getBoxPos() const
{
	return this->boxPos;
}
glm::vec3 CollisionBox::getBoxSize() const
{
	return this->boxSize;
}
glm::mat4 CollisionBox::getModelMatrix() const
{
	return this->model;
}
void CollisionBox::setBoxPos(glm::vec2 newBoxPos)
{
	this->boxPos = glm::vec3(newBoxPos, 0.0f);
}
void CollisionBox::setBoxSize(glm::vec2 newSize)
{
	this->boxSize = glm::vec3(newSize, 0.0f);
}
void CollisionBox::setModelMatrix(glm::mat4 newModel)
{
	this->model = newModel;
}
void CollisionBox::draw(GLuint textureIndex, Action currentAction, float deltaTime)
{
    
    

    glBindVertexArray(this->VAO);   

    glDrawElements(
        GL_TRIANGLES,
        static_cast<GLsizei>(this->indices.size()),
        GL_UNSIGNED_INT,
        (void*)0
    );
    glBindVertexArray(0);
}