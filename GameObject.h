#pragma once
#include <GL/glew.h>
#include <GLM/glm.hpp>
#include<vector>
class GameObject {
private:

    GLuint VAO, VBO, EBO;
    GLuint shaderProgram;

    static const std::vector<GLfloat> vertices;
    static const std::vector<GLuint> indices;

public:
    glm::vec3 position;
    glm::vec3 scale;
    GLuint texture;
    GameObject();
    void setupBuffers();
    void createShaderProgram();
    void drawObject(glm::mat4 model, glm::mat4 view, glm::mat4 projection, glm::vec3  CameraPosition);
    GLuint loadTexture(const char* path);
};
