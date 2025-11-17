#include "PlayerClass.hpp"

Player::Player(const std::vector<GLfloat>& vertexData, const std::vector<GLuint> indiceData) : ObjectPrimitive(vertexData, indiceData)
{

}

void Player::draw(GLuint textureIndex, Action currentAction, float deltaTime)
{
    if (textureIndex >= this->textureIDs.size())
    {
        std::cout << "Error: Tried to draw with invalid texture index.\n";
        return;
    }

    this->spriteFrameTime += deltaTime;
    float fps = 4.0f;
    int frameCount = 4;
    int rowsTotalNumber = 2;
    int columnsTotalNumber = 2;

    if (currentAction == Action::Idle)
    {
        fps = 4.0f;
        frameCount = 4;
        rowsTotalNumber = 2;
        columnsTotalNumber = 2;
    }
    else if (currentAction == Action::Moving)
    {
        fps = 4.0f;
        frameCount = 8;
        rowsTotalNumber = 2;
        columnsTotalNumber = 4;
    }
    else if (currentAction == Action::EnemyIdle)
    {
        fps = 9.0f;
        frameCount = 9;
        rowsTotalNumber = 1;
        columnsTotalNumber = 9;
    }
    else if (currentAction == Action::EnemyAttack)
    {
        fps = 12.0f;
        frameCount = 12;
        rowsTotalNumber = 1;
        columnsTotalNumber = 12;
    }

    int frame = static_cast<int>(this->spriteFrameTime * fps) % frameCount;
    int currentColumn = frame % columnsTotalNumber;
    int currentRow = frame / columnsTotalNumber;

    glm::vec2 frameSize(1.0f / columnsTotalNumber, 1.0f / rowsTotalNumber);
    glm::vec2 frameOffset(currentColumn * frameSize.x, currentRow * frameSize.y);
    glUseProgram(this->programID);


    GLint sizeLoc = glGetUniformLocation(this->programID, "uFrameSize");
    GLint offSetLoc = glGetUniformLocation(this->programID, "uFrameOffset");

    glUniform2f(sizeLoc, frameSize.x, frameSize.y);
    glUniform2f(offSetLoc, frameOffset.x, frameOffset.y);
    const GLenum unit = GL_TEXTURE0 + static_cast<GLint>(textureIndex);
    glActiveTexture(unit);
    glBindTexture(GL_TEXTURE_2D, this->textureIDs[textureIndex]);
    GLint TextureLoc = glGetUniformLocation(this->programID, "ourTexture");
    glUniform1i(TextureLoc, static_cast<GLint>(textureIndex));

    
    glBindVertexArray(this->VAO);

    glDrawElements(
        GL_TRIANGLES,
        static_cast<GLsizei>(this->indices.size()),
        GL_UNSIGNED_INT,
        (void*)0
    );
    glBindVertexArray(0);
}

glm::vec3 Player::getPlayerPos() const
{
    return this->playerPos;
}
glm::vec3 Player::getPlayerBoxSize() const
{
    return this->playerBoxSize;
}
void Player::setPlayerBoxSize(glm::vec2 newBoxSize)
{
    this->playerBoxSize = glm::vec3(newBoxSize, 0.0f);
}
void Player::setPlayerPos(glm::vec2 newPos) 
{
    this->playerPos = glm::vec3(newPos, 0.0f);
}

