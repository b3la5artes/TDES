
#pragma once

#include "Engine/CSceneBase.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <array>
#include <vector>

class Scene1 : public CSceneBase
{
public:
    Scene1();
    ~Scene1();

    virtual void DrawScene(float deltaTime);
    virtual void ProcessSceneInput(GLFWwindow* window, float deltaTime);

    void ShowGUI();

private:
    static const int NUM_PILHAS = 5;
    static const int MAX_CUBOS = 10;

    struct Cube
    {
        glm::vec3 color;
    };

    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
    };

    GLuint shaderProgram = 0;
    GLuint cubeVAO = 0;
    GLuint cubeVBO = 0;

    std::array<std::vector<Cube>, NUM_PILHAS> pilhas;

    float spawnTimer = 0.0f;
    int totalCubos = 0;

    glm::vec3 cameraPosition = glm::vec3(0.0f, 7.0f, 13.0f);

    GLuint CreateShaderProgram();
    void CreateCube();
    void DrawCube(const glm::vec3& position,
        const glm::vec3& scale,
        const glm::vec3& color);

    void GenerateRandomCube();
    void ResetSimulation();
    bool AllStacksFull() const;
};
