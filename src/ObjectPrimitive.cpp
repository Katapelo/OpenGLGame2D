#include "ObjectPrimitive.hpp"

ObjectPrimitive::ObjectPrimitive(const std::vector<GLfloat>& vertexData, const std::vector<GLuint> indiceData)
    : vertices(vertexData), indices(indiceData), programID(0), VAO(0), VBO(0), IBO(0), textureIDs()
{

}
ObjectPrimitive::~ObjectPrimitive()
{
    if (this->programID != 0)
        glDeleteProgram(this->programID);
    if (this->VAO != 0)
        glDeleteVertexArrays(1, &this->VAO);
    if (this->IBO != 0)
        glDeleteBuffers(1, &this->IBO);
    if (this->VBO != 0)
        glDeleteBuffers(1, &this->VBO);
    if (!textureIDs.empty()) {
        glDeleteTextures(static_cast<GLsizei>(textureIDs.size()), textureIDs.data());
    }

}
void ObjectPrimitive::setupBuffersNoTextures()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &IBO);

    //Bind VAO
    glBindVertexArray(VAO);

    //Bind VBO
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(GLfloat),
        vertices.data(),
        GL_STATIC_DRAW
    );
    //Bind IBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(GLuint),
        indices.data(),
        GL_STATIC_DRAW	
    );
    

    glVertexAttribPointer
    (
        0,                    // attribute 0, must match the layout location in the shader
        3,                    // size of each attribute (3 floats)
        GL_FLOAT,             // type of data
        GL_FALSE,             // should be normalized?
        3 * sizeof(float), // stride for this attribute
        (void*)0					  // initial offset for array buffer
    );
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}
void ObjectPrimitive::SetupBuffersWithTextures()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &IBO);

    //Bind VAO for player
    glBindVertexArray(VAO);

    //Bind VBO for player
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(GLfloat),
        vertices.data(),
        GL_STATIC_DRAW
    );
    //Bind IBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(GLuint),
        indices.data(),
        GL_STATIC_DRAW
    );
    

    // position attribute
    glVertexAttribPointer
    (
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        8 * sizeof(float),
        (void*)0
    );
    glEnableVertexAttribArray(0);
    // color attribute
    glVertexAttribPointer
    (
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        8 * sizeof(float),
        (void*)(3 * sizeof(float))
    );
    glEnableVertexAttribArray(1);
    //texture coord attribute
    glVertexAttribPointer
    (
        2,                    // attribute 0, must match the layout location in the shader
        2,                    // size of each attribute (3 floats)
        GL_FLOAT,             // type of data
        GL_FALSE,             // should be normalized?
        8 * sizeof(float), // stride for this attribute
        (void*)(6 * sizeof(float))					  // initial offset for array buffer
    );
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}
void ObjectPrimitive::setupShaders(const char* vertexFilePath, const char* fragmentFilePath)
{
	this->programID = LoadShaders(vertexFilePath, fragmentFilePath);
}
void ObjectPrimitive::draw(GLuint textureIndex, Action currentAction, float deltaTime)
{
    if (textureIndex >= this->textureIDs.size())
    {
        std::cout << "Error: Tried to draw with invalid texture index.\n";
        return;
    }
    glUseProgram(this->programID);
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
void ObjectPrimitive::LoadTextures(const char* texturePath)
{
    //TEXTURES
    GLuint newTextureID = 0;
    
    glGenTextures(1, &newTextureID);
    glBindTexture(GL_TEXTURE_2D, newTextureID);


    //Texture parameters
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    //texture details
    stbi_set_flip_vertically_on_load(true);
    int texHeight, texWidth, nrChannels;
    unsigned char* data = stbi_load(texturePath, &texWidth, &texHeight, &nrChannels, 0);

    if (data)
    {
        GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, texWidth, texHeight, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        std::cout << "Loaded Texture succesfully\n";

        this->textureIDs.push_back(newTextureID);
    }
    else
    {
        std::cout << "Failed to load texture\n";
        glDeleteTextures(1, &newTextureID);
    }

    stbi_image_free(data);
}
GLuint ObjectPrimitive::getProgramID() const
{
    return this->programID;
}
GLuint ObjectPrimitive::getVAO() const
{
    return this->VAO;
}
GLuint ObjectPrimitive::getVBO() const
{
    return this->VBO;
}
GLuint ObjectPrimitive::getIBO() const
{
    return this->IBO;
}
GLint ObjectPrimitive::getindicesSize() const    
{
    return static_cast<GLint>(this->indices.size());
}
GLint ObjectPrimitive::getverticesSize() const
{
    return static_cast<GLint>(this->vertices.size());
}