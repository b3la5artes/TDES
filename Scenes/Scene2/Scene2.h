#pragma once

#include "Engine/CSceneBase.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

class Scene2 : public CSceneBase
{
public:
    Scene2();
    ~Scene2();

    void DrawScene(float deltaTime) override;
    void ProcessSceneInput(GLFWwindow* window, float deltaTime) override;
    void ShowGUI();

private:
    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
        glm::vec2 texCoord;
    };

    GLuint shaderProgram = 0;
    GLuint cubeVAO = 0;
    GLuint cubeVBO = 0;

    GLuint grassTexture = 0;
    GLuint crateTexture = 0;
    GLuint houseTexture = 0;

    glm::vec3 cameraPosition = glm::vec3(11.0f, 8.0f, 15.0f);

    float cameraYaw = -130.0f;
    float cameraPitch = -15.0f;

    bool firstMouse = true;
    double lastMouseX = 0.0;
    double lastMouseY = 0.0;

    GLuint CreateShaderProgram();
    GLuint LoadTexture(const char* filename);

    void CreateCube();

    void DrawBox(
        const glm::vec3& position,
        const glm::vec3& scale,
        GLuint texture,
        const glm::vec2& uvMin = glm::vec2(0.0f, 0.0f),
        const glm::vec2& uvMax = glm::vec2(1.0f, 1.0f),
        float rotationZ = 0.0f
    );

    void DestroyTexture(GLuint& texture);
};