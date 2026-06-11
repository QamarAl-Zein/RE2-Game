#include"Ground.h"
#include <STB/stb_image.h>
#include<GLM/glm.hpp>
#include<GLM/gtc/matrix_transform.hpp>
#include<GLM/gtc/type_ptr.hpp>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include<vector>

static const char* G_VertexShaderCode = R"(
#version 330 core
layout(location = 0) in vec3 gpos;     // Vertex position
layout(location = 2) in vec2 gTex;     // Texture coordinates

out vec2 G_texCoord;
uniform mat4 gview;
uniform mat4 gprojection;
void main()
{
  gl_Position = gprojection * gview * vec4(gpos.x,gpos.y,gpos.z, 1.0);
    G_texCoord = gTex;
}
)";
static const char* G_FragmentShaderCode = R"(
#version 330 core
in vec2 G_texCoord;
out vec4 gfragmentcolor;

uniform sampler2D gtex;   // Texture sampler

void main()
{
    gfragmentcolor = texture(gtex, G_texCoord);
}
)";
Ground::Ground() {
    setupBuffers();
    createShaderProgram();
}

const std::vector< GLfloat> Ground::G_vertices = {
    -100.0f, -1.0f, 100.0f, 0.0f, 0.0f,
        -100.0f, -1.0f, -100.0f, 0.0f, 100.0f,
        100.0f, -1.0f, -100.0f, 100.0f, 100.0f,
        100.0f, -1.0f, 100.0f, 100.0f, 0.0f,
};
const std::vector<GLuint> Ground::G_indices = {
    0,1,2,0,2,3
};
void Ground::setupBuffers() {

    glGenVertexArrays(1, &G_VAO);
    glBindVertexArray(G_VAO);

    glGenBuffers(1, &G_VBO);
    glGenBuffers(1, &G_EBO);

    glBindBuffer(GL_ARRAY_BUFFER, G_VBO);
    glBufferData(GL_ARRAY_BUFFER, G_vertices.size() * sizeof(GLfloat), G_vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, G_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, G_indices.size() * sizeof(GLuint), G_indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
}
void Ground::createShaderProgram()
{
    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &G_VertexShaderCode, nullptr);
    glCompileShader(vs);

    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &G_FragmentShaderCode, nullptr);
    glCompileShader(fs);

    Ground::G_shaderProgram = glCreateProgram();
    glAttachShader(G_shaderProgram, vs);
    glAttachShader(G_shaderProgram, fs);
    glLinkProgram(G_shaderProgram);
}
void Ground::drawGround(glm::mat4 gview, glm::mat4 gprojection) {
    glUseProgram(G_shaderProgram);

    glBindTexture(GL_TEXTURE_2D, this->gtexture);


    glUniformMatrix4fv(glGetUniformLocation(G_shaderProgram, "gview"), 1, GL_FALSE, glm::value_ptr(gview));
    glUniformMatrix4fv(glGetUniformLocation(G_shaderProgram, "gprojection"), 1, GL_FALSE, glm::value_ptr(gprojection));

    glBindVertexArray(G_VAO);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

GLuint Ground::loadTexture(const char* path) {
    GLuint textureID;
    glGenTextures(1, &textureID);

    int width, height, numChannels;
    stbi_set_flip_vertically_on_load(true);

    unsigned char* data = stbi_load(path, &width, &height, &numChannels, 0);

    if (data) {
        GLuint format = (numChannels == 4) ? GL_RGBA : GL_RGB;

        glBindTexture(GL_TEXTURE_2D, textureID);

        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        stbi_image_free(data);
    }
    else {
        std::cout << "Texture failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    return textureID;
}









