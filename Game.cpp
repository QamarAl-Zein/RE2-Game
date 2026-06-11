#include "GameObject.h"
#include "Scene.h"
#include "Ground.h"
#include "Camera.h"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <iostream>

int main() {
    // GLFW initialization
    if (!glfwInit()) {
        std::cout << "Failed at initialization \n";
        return -1;
    }

    // Open GL setting
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Medieval Dugeon Scene", nullptr, nullptr);
    glfwMakeContextCurrent(window);

    // GLEW initialization
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cout << "Failed at GLEW initialization \n";
        return -1;
    }

    // Set window position on screen
    //glfwSetWindowPos(window, 400, 0);

    // Get window width & height (used later in projection)
    int w, h;
    glfwGetWindowSize(window, &w, &h);

    Camera myCamera;
    myCamera.CameraPosition = glm::vec3(2.5f, 1.0f, 40.0f);
    myCamera.yaw = -90.0f;
    myCamera.UpdateCameraFront();

    Scene myScene;
    myScene.setupLevel();
   myScene.initRE4();

    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.15f, 0.16f, 0.18f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS);

        float speed = 0.45f;

        // 1. بنثبت الموقع الحالي قبل ما نعمل اي شي
        glm::vec3 nextPos = myCamera.CameraPosition;

        // 2. بدال ما نحرك الكاميرا فوراً، بنحسب الموقع "المقترح" ونخزنه في nextPos
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            // جوا الكاميرا بنحسب الخطوة لقدام (مثل ما بتعمل دالة MoveForward)
            nextPos += myCamera.FrontPosition * speed;
        }

        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            // بنحسب الخطوة لورا
            nextPos -= myCamera.FrontPosition * speed;
        }

        // 3. وبنعطيه الموقع المقترح للمحاكمة (myScene) مننادي المفنكشن
        if (!myScene.checkAllCollisions(nextPos)) {
            // إذا الطريق فاضي (! تعني ليس تصادم)، هلق وبس بنحدث موقع الكاميرا
            myCamera.CameraPosition = nextPos;
        }

        // الدوران بضل مثل ما هو لانه ما بهمه الموقع (الترتيب ما بفرق هون)
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) myCamera.TurnLeft();
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) myCamera.TurnRight();

        glm::mat4 view = myCamera.GetViewMatrix();
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), (float)w / h, 0.1f, 100.0f);

        myScene.render(view, projection, myCamera.CameraPosition);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}