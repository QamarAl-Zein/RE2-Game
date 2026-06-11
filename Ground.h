#pragma once
#include <GL/glew.h>
#include <GLM/glm.hpp>
#include<vector>
class Ground {
private:

    GLuint G_VAO, G_VBO, G_EBO, G_shaderProgram;

    static const std::vector<GLfloat> G_vertices;
    static const std::vector<GLuint> G_indices;

public:
    GLuint gtexture;
    Ground();
    void setupBuffers();
    void createShaderProgram();
    void drawGround(glm::mat4 view, glm::mat4 projection);
    GLuint loadTexture(const char* path);
};