#pragma once
#include "Engine/CSceneBase.h"
#include "Engine/CCamera.h"
#include "Engine/CGridAxis.h"
#include "Engine/CShader.h"
#pragma once

#include "Engine/CSceneBase.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include <vector>

class Scene0 : public CSceneBase
{
public:
    Scene0();
    ~Scene0();

    virtual void DrawScene(float deltaTime);
    void ProcessSceneInput(GLFWwindow* window, float deltaTime);
    void ShowGUI();

private:
    struct Mesh
    {
        GLuint VAO = 0;
        GLuint VBO = 0;
        GLsizei vertexCount = 0;
    };

    struct Vertex
    {
        glm::vec3 position;
        glm::vec3 normal;
    };

    GLuint shaderProgram = 0;

    Mesh sphere;
    Mesh cylinder;
    Mesh cone;
    Mesh plane;

    float animationTime = 0.0f;
    float snowmanAngle = 0.0f;

    glm::vec3 cameraPosition = glm::vec3(0.0f, 5.0f, 13.0f);
    float cameraYaw = -90.0f;
    float cameraPitch = -15.0f;

    bool firstMouse = true;
    double lastMouseX = 0.0;
    double lastMouseY = 0.0;

    std::vector<glm::vec3> snowPositions;

    GLuint CreateShaderProgram();
    Mesh CreateMesh(const std::vector<Vertex>& vertices);

    void CreateSphere();
    void CreateCylinder();
    void CreateCone();
    void CreatePlane();

    void DrawMesh(
        const Mesh& mesh,
        const glm::mat4& model,
        const glm::vec3& color
    );

    void DrawTree(
        const glm::vec3& position,
        const glm::vec3& scale
    );

    void DrawSnowman(float angle);

    void DestroyMesh(Mesh& mesh);
};
