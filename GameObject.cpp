#pragma warning(push, 0)
#define STB_IMAGE_IMPLEMENTATION
#include"GameObject.h"
#include"Scene.h"
#include"Camera.h"
#include <STB/stb_image.h>
#pragma warning(pop)
#include<GLM/glm.hpp>
#include<GLM/gtc/matrix_transform.hpp>
#include<GLM/gtc/type_ptr.hpp>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include<vector>

static const char* VertexShaderCode = R"(
#version 330 core
layout(location = 0) in vec3 apos;     // Vertex position
layout(location = 1) in vec3 anormal;
layout(location = 2) in vec2 aTex;     // Texture coordinates

out vec2 texCoord;
out vec3 Normal;
out vec3 FragPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{   FragPos=vec3(model*vec4(apos,1.0));
    Normal=mat3(transpose(inverse(model)))*anormal;
    texCoord = aTex;
    gl_Position = projection * view *vec4(FragPos, 1.0);
}
)";

static const char* FragmentShaderCode = R"(
#version 330 core
in vec2 texCoord;
in vec3 Normal;
in vec3 FragPos;

out vec4 fragmentcolor;

uniform sampler2D tex0;   // Texture sampler
uniform vec3 lightPositions[3];
uniform vec3 viewPos;
uniform vec3 lightColor;
vec3 calculatePointLight(vec3 lightPos, vec3 normal, vec3 fragPos, vec3 lightCol) {
    vec3 lightDir = normalize(lightPos - fragPos);
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    // Attenuation
    float distance = length(lightPos - fragPos);
    float attenuation = 1.0 / (1.0 + 0.02 * distance + 0.007 * (distance * distance));
    
    return lightCol * diff * attenuation;
}
void main()
{  vec3 norm = normalize(Normal);
    vec3 texRGB = texture(tex0, texCoord).rgb;

    // إضاءة محيطة ثابتة خفيفة
    vec3 ambient = 0.15 * lightColor;

    // جمع تأثير الثلاث نقاط ضوء باستخدام Loop
    vec3 totalDiffuse = vec3(0.0);
    for(int i = 0; i < 3; i++) {
        totalDiffuse += calculatePointLight(lightPositions[i], norm, FragPos, lightColor);
    }

    vec3 result = (ambient + totalDiffuse) * texRGB;
    fragmentcolor = vec4(result, 1.0);
}
)";

GameObject::GameObject() {
    setupBuffers();
    createShaderProgram();
}
const std::vector< GLfloat>GameObject::vertices = {
    // Back face
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, 0.0f,0.0f,-1.0f,
     0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,0.0f,-1.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 0.0f,0.0f,-1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,0.0f,-1.0f,

    // Front face                      
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f,0.0f,1.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,0.0f,1.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 0.0f,0.0f,1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f,0.0f,1.0f,

    // Left face                       
    -0.5f,  0.5f,  0.5f,  1.0f, 0.0f, -1.0f,0.0f,0.0f,
    -0.5f,  0.5f, -0.5f,  1.0f, 1.0f, -1.0f,0.0f,0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, -1.0f,0.0f,0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, -1.0f,0.0f,0.0f,

    // Right face                      
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 1.0f,0.0f,0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 1.0f, 1.0f,0.0f,0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 1.0f,0.0f,0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,0.0f,0.0f,

     // Bottom face                    
     -0.5f, -0.5f, -0.5f,  0.0f, 1.0f, 0.0f,-1.0f,0.0f,
      0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f,-1.0f,0.0f,
      0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,-1.0f,0.0f,
     -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 0.0f,-1.0f,0.0f,

     // Top face                       
     -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,  0.0f,1.0f,0.0f,
      0.5f,  0.5f, -0.5f,  1.0f, 1.0f,  0.0f,1.0f,0.0f,
      0.5f,  0.5f,  0.5f,  1.0f, 0.0f,  0.0f,1.0f,0.0f,
     -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,  0.0f,1.0f,0.0f
};
const std::vector<GLuint> GameObject::indices = {
   0, 1, 2,    2, 3, 0,    // Back
   4, 5, 6,    6, 7, 4,    // Front
   8, 9, 10,   10, 11, 8,  // Left
   12, 13, 14, 14, 15, 12, // Right
   16, 17, 18, 18, 19, 16, // Bottom
   20, 21, 22, 22, 23, 20  // Top
};
void GameObject::setupBuffers() {

    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GLfloat), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
    glEnableVertexAttribArray(1);
}
void GameObject::createShaderProgram()
{
    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &VertexShaderCode, nullptr);
    glCompileShader(vs);

    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &FragmentShaderCode, nullptr);
    glCompileShader(fs);

    GameObject::shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vs);
    glAttachShader(shaderProgram, fs);
    glLinkProgram(shaderProgram);
}
void GameObject::drawObject(glm::mat4 model, glm::mat4 view, glm::mat4 projection, glm::vec3  CameraPosition) {
    glUseProgram(shaderProgram);

    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

    glm::vec3 lightPositions[] = {
        glm::vec3(19.0f, 3.0f, -22.0f),  // 1. عند السرير (الغرفة)
        glm::vec3(0.0f, 3.0f, -5.0f),    // 2. في السجن (الدنجن)
        glm::vec3(10.0f, 3.0f, -15.0f)   // 3. نقطة جديدة (مثلاً في الممر بينهما)
    };

    glBindVertexArray(VAO);
    glUniform3fv(glGetUniformLocation(shaderProgram, "lightPositions"), 3, glm::value_ptr(lightPositions[0]));

    glUniform3f(glGetUniformLocation(shaderProgram, "lightColor"), 1.0f, 0.8f, 0.5f);
    glUniform3f(glGetUniformLocation(shaderProgram, "viewPos"), CameraPosition.x, CameraPosition.y, CameraPosition.z);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
GLuint GameObject::loadTexture(const char* path) {
    GLuint textureID;
    glGenTextures(1, &textureID);

    int width, height, numChannels;
    stbi_set_flip_vertically_on_load(true);

    unsigned char* data = stbi_load(path, &width, &height, &numChannels, 0);

    if (data) {
        GLuint format = (numChannels == 4) ? GL_RGBA : GL_RGB;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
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
