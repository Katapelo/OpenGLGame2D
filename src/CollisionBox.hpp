#include "ObjectPrimitive.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class CollisionBox : public ObjectPrimitive
{
public:
	CollisionBox(const std::vector<GLfloat>& vertexData, const std::vector<GLuint> indiceData);
	~CollisionBox() override = default;
	glm::vec3 getBoxPos() const;
	glm::vec3 getBoxSize() const;
	glm::mat4 getModelMatrix() const;
	void setBoxPos(glm::vec2 newBoxPos);
	void setBoxSize(glm::vec2 newSize);
	void setModelMatrix(glm::mat4 newModel);
	void draw(GLuint textureIndex = 0, Action currentAction = Action::Idle, float deltaTime = 0) override;
private:
	glm::vec3 boxPos;
	glm::vec3 boxSize;
	glm::mat4 model;
protected:

};