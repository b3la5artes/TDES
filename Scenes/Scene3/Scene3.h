#pragma once

#include "Engine/CSceneBase.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <vector>

class Scene3 : public CSceneBase
{
public:
    Scene3();
    ~Scene3();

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

    GLuint vao = 0;
    GLuint vbo = 0;
    GLsizei vertexCount = 0;

    GLuint groundVao = 0;
    GLuint groundVbo = 0;
    GLsizei groundVertexCount = 0;

    GLuint houseTexture = 0;
    GLuint grassTexture = 0;

    glm::vec3 cameraPosition =
        glm::vec3(18.0f, 9.0f, 20.0f);

    float cameraYaw = -132.0f;
    float cameraPitch = -15.0f;

    bool firstMouse = true;
    double lastMouseX = 0.0;
    double lastMouseY = 0.0;

    GLuint CreateShaderProgram();
    GLuint LoadTexture(const char* filename);

    bool LoadCasa(const char* filename);

    void CreateMesh(
        const std::vector<Vertex>& vertices
    );

    void CreateGround();

    void DestroyMesh();
    void DestroyGround();
    void DestroyTextures();
};