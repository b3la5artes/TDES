
#include "Scene0.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cmath>
#include <iostream>
#include <string>

// ------------------------------------------------------------
// Shaders
// ------------------------------------------------------------

GLuint Scene0::CreateShaderProgram()
{
    const char* vertexSource = R"(
        #version 330 core

        layout(location = 0) in vec3 aPosition;
        layout(location = 1) in vec3 aNormal;

        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;

        out vec3 Normal;
        out vec3 FragPos;

        void main()
        {
            vec4 worldPosition = model * vec4(aPosition, 1.0);

            FragPos = worldPosition.xyz;
            Normal = mat3(transpose(inverse(model))) * aNormal;

            gl_Position = projection * view * worldPosition;
        }
    )";

    const char* fragmentSource = R"(
        #version 330 core

        in vec3 Normal;
        in vec3 FragPos;

        uniform vec3 objectColor;

        out vec4 FragColor;

        void main()
        {
            vec3 lightDirection = normalize(vec3(-0.5, 1.0, 0.4));

            float diffuse = max(
                dot(normalize(Normal), lightDirection),
                0.0
            );

            float ambient = 0.35;

            vec3 result = objectColor * (ambient + diffuse * 0.65);

            FragColor = vec4(result, 1.0);
        }
    )";

    auto compileShader = [](GLenum type, const char* source) -> GLuint
        {
            GLuint shader = glCreateShader(type);
            glShaderSource(shader, 1, &source, nullptr);
            glCompileShader(shader);

            GLint success = 0;
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

            if (!success)
            {
                char log[1024];
                glGetShaderInfoLog(shader, 1024, nullptr, log);
                std::cerr << "Erro ao compilar shader: " << log << std::endl;
            }

            return shader;
        };

    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

    GLuint program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    GLint success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success)
    {
        char log[1024];
        glGetProgramInfoLog(program, 1024, nullptr, log);
        std::cerr << "Erro ao linkar shader: " << log << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}

// ------------------------------------------------------------
// Criação dos buffers
// ------------------------------------------------------------

Scene0::Mesh Scene0::CreateMesh(const std::vector<Vertex>& vertices)
{
    Mesh mesh;

    if (vertices.empty())
        return mesh;

    mesh.vertexCount = static_cast<GLsizei>(vertices.size());

    glGenVertexArrays(1, &mesh.VAO);
    glGenBuffers(1, &mesh.VBO);

    glBindVertexArray(mesh.VAO);

    glBindBuffer(GL_ARRAY_BUFFER, mesh.VBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, position)
    );

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, normal)
    );

    glBindVertexArray(0);

    return mesh;
}

void Scene0::DestroyMesh(Mesh& mesh)
{
    if (mesh.VAO)
        glDeleteVertexArrays(1, &mesh.VAO);

    if (mesh.VBO)
        glDeleteBuffers(1, &mesh.VBO);

    mesh = Mesh{};
}

// ------------------------------------------------------------
// Geração de primitivas
// ------------------------------------------------------------

void Scene0::CreateSphere()
{
    std::vector<Vertex> vertices;

    const int stacks = 20;
    const int sectors = 24;

    for (int i = 0; i < stacks; i++)
    {
        float phi1 = glm::pi<float>() * i / stacks;
        float phi2 = glm::pi<float>() * (i + 1) / stacks;

        for (int j = 0; j < sectors; j++)
        {
            float theta1 = 2.0f * glm::pi<float>() * j / sectors;
            float theta2 = 2.0f * glm::pi<float>() * (j + 1) / sectors;

            auto point = [](float phi, float theta)
                {
                    return glm::vec3(
                        sin(phi) * cos(theta),
                        cos(phi),
                        sin(phi) * sin(theta)
                    );
                };

            glm::vec3 a = point(phi1, theta1);
            glm::vec3 b = point(phi2, theta1);
            glm::vec3 c = point(phi2, theta2);
            glm::vec3 d = point(phi1, theta2);

            vertices.push_back({ a, a });
            vertices.push_back({ b, b });
            vertices.push_back({ c, c });

            vertices.push_back({ a, a });
            vertices.push_back({ c, c });
            vertices.push_back({ d, d });
        }
    }

    sphere = CreateMesh(vertices);
}

void Scene0::CreateCylinder()
{
    std::vector<Vertex> vertices;

    const int segments = 32;

    for (int i = 0; i < segments; i++)
    {
        float a1 = 2.0f * glm::pi<float>() * i / segments;
        float a2 = 2.0f * glm::pi<float>() * (i + 1) / segments;

        glm::vec3 p1(cos(a1), 0, sin(a1));
        glm::vec3 p2(cos(a2), 0, sin(a2));
        glm::vec3 p3(cos(a2), 1, sin(a2));
        glm::vec3 p4(cos(a1), 1, sin(a1));

        vertices.push_back({ p1, glm::vec3(cos(a1), 0, sin(a1)) });
        vertices.push_back({ p2, glm::vec3(cos(a2), 0, sin(a2)) });
        vertices.push_back({ p3, glm::vec3(cos(a2), 0, sin(a2)) });

        vertices.push_back({ p1, glm::vec3(cos(a1), 0, sin(a1)) });
        vertices.push_back({ p3, glm::vec3(cos(a2), 0, sin(a2)) });
        vertices.push_back({ p4, glm::vec3(cos(a1), 0, sin(a1)) });
    }

    cylinder = CreateMesh(vertices);
}

void Scene0::CreateCone()
{
    std::vector<Vertex> vertices;

    const int segments = 32;

    for (int i = 0; i < segments; i++)
    {
        float a1 = 2.0f * glm::pi<float>() * i / segments;
        float a2 = 2.0f * glm::pi<float>() * (i + 1) / segments;

        glm::vec3 p1(cos(a1), 0, sin(a1));
        glm::vec3 p2(cos(a2), 0, sin(a2));
        glm::vec3 top(0, 1, 0);

        glm::vec3 normal1 = glm::normalize(
            glm::cross(p2 - p1, top - p1)
        );

        vertices.push_back({ p1, normal1 });
        vertices.push_back({ p2, normal1 });
        vertices.push_back({ top, normal1 });
    }

    cone = CreateMesh(vertices);
}

void Scene0::CreatePlane()
{
    std::vector<Vertex> vertices;

    glm::vec3 normal(0, 1, 0);

    vertices.push_back({ {-0.5f, 0, -0.5f}, normal });
    vertices.push_back({ { 0.5f, 0, -0.5f}, normal });
    vertices.push_back({ { 0.5f, 0,  0.5f}, normal });

    vertices.push_back({ {-0.5f, 0, -0.5f}, normal });
    vertices.push_back({ { 0.5f, 0,  0.5f}, normal });
    vertices.push_back({ {-0.5f, 0,  0.5f}, normal });

    plane = CreateMesh(vertices);
}

// ------------------------------------------------------------
// Construtor e destrutor
// ------------------------------------------------------------

Scene0::Scene0()
{
    shaderProgram = CreateShaderProgram();

    CreateSphere();
    CreateCylinder();
    CreateCone();
    CreatePlane();

    // Posições das partículas de neve.
    snowPositions = {
        {-5, 5, -3}, {-3, 7, -2}, {-1, 6, -4},
        { 1, 5, -3}, { 3, 7, -2}, { 5, 6, -4},
        {-4, 8,  1}, {-2, 6,  2}, { 0, 8,  1},
        { 2, 6,  2}, { 4, 8,  1}, { 5, 5,  3}
    };
}

Scene0::~Scene0()
{
    DestroyMesh(sphere);
    DestroyMesh(cylinder);
    DestroyMesh(cone);
    DestroyMesh(plane);

    if (shaderProgram)
        glDeleteProgram(shaderProgram);
}

// ------------------------------------------------------------
// Desenho de uma primitiva
// ------------------------------------------------------------

void Scene0::DrawMesh(
    const Mesh& mesh,
    const glm::mat4& model,
    const glm::vec3& color
)
{
    if (!mesh.VAO)
        return;

    glUseProgram(shaderProgram);

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, "model"),
        1, GL_FALSE, glm::value_ptr(model)
    );

    glUniform3fv(
        glGetUniformLocation(shaderProgram, "objectColor"),
        1, glm::value_ptr(color)
    );

    glBindVertexArray(mesh.VAO);
    glDrawArrays(GL_TRIANGLES, 0, mesh.vertexCount);
    glBindVertexArray(0);
}

// ------------------------------------------------------------
// Árvore parametrizada por posição e escala
// ------------------------------------------------------------

void Scene0::DrawTree(
    const glm::vec3& position,
    const glm::vec3& scale
)
{
    glm::mat4 model(1.0f);

    // Tronco
    model = glm::translate(
        glm::mat4(1.0f),
        position
    );

    model = glm::scale(
        model,
        glm::vec3(scale.x * 0.18f, scale.y * 0.75f, scale.z * 0.18f)
    );

    DrawMesh(cylinder, model, glm::vec3(0.65f, 0.25f, 0.05f));

    // Copa inferior
    model = glm::translate(
        glm::mat4(1.0f),
        position + glm::vec3(0, scale.y * 0.45f, 0)
    );

    model = glm::scale(
        model,
        glm::vec3(scale.x, scale.y * 0.65f, scale.z)
    );

    DrawMesh(cone, model, glm::vec3(0.02f, 0.35f, 0.04f));

    // Copa superior
    model = glm::translate(
        glm::mat4(1.0f),
        position + glm::vec3(0, scale.y * 0.85f, 0)
    );

    model = glm::scale(
        model,
        glm::vec3(scale.x * 0.75f, scale.y * 0.55f, scale.z * 0.75f)
    );

    DrawMesh(cone, model, glm::vec3(0.02f, 0.65f, 0.04f));
}

// ------------------------------------------------------------
// Boneco de neve
// ------------------------------------------------------------

void Scene0::DrawSnowman(float angle)
{
    glm::mat4 rotation(1.0f);

    rotation = glm::translate(
        rotation,
        glm::vec3(2.5f, 0.0f, 0.0f)
    );

    rotation = glm::rotate(
        rotation,
        glm::radians(angle),
        glm::vec3(0, 0, 1)
    );

    // Base
    glm::mat4 model = glm::translate(
        rotation,
        glm::vec3(0, 0.75f, 0)
    );

    model = glm::scale(model, glm::vec3(0.85f));

    DrawMesh(sphere, model, glm::vec3(0.95f, 0.95f, 1.0f));

    // Corpo intermediário
    model = glm::translate(
        rotation,
        glm::vec3(0, 1.75f, 0)
    );

    model = glm::scale(model, glm::vec3(0.58f));

    DrawMesh(sphere, model, glm::vec3(0.95f, 0.95f, 1.0f));

    // Cabeça
    model = glm::translate(
        rotation,
        glm::vec3(0, 2.55f, 0)
    );

    model = glm::scale(model, glm::vec3(0.42f));

    DrawMesh(sphere, model, glm::vec3(0.95f, 0.95f, 1.0f));

    // Olhos
    for (float x : {-0.15f, 0.15f})
    {
        model = glm::translate(
            rotation,
            glm::vec3(x, 2.65f, 0.36f)
        );

        model = glm::scale(model, glm::vec3(0.055f));

        DrawMesh(sphere, model, glm::vec3(0.0f, 0.0f, 0.0f));
    }

    // Nariz
  // Nariz em formato de cone
    model = glm::translate(
        rotation,
        glm::vec3(0, 2.48f, 0.42f)
    );

    // O cone aponta originalmente para +Y.
    // Esta rotação faz a ponta apontar para +Z, em direção à câmera.
    model = glm::rotate(
        model,
        glm::radians(90.0f),
        glm::vec3(1, 0, 0)
    );

    model = glm::scale(
        model,
        glm::vec3(0.10f, 0.28f, 0.10f)
    );

    DrawMesh(cone, model, glm::vec3(1.0f, 0.35f, 0.02f));

    // Botões
    for (float y : {1.55f, 1.85f, 2.10f})
    {
        model = glm::translate(
            rotation,
            glm::vec3(0, y, 0.54f)
        );

        model = glm::scale(model, glm::vec3(0.07f));

        DrawMesh(sphere, model, glm::vec3(0.9f, 0.02f, 0.02f));
    }

    // Aba do chapéu
    model = glm::translate(
        rotation,
        glm::vec3(0, 2.95f, 0)
    );

    model = glm::scale(model, glm::vec3(0.52f, 0.06f, 0.52f));

    DrawMesh(cylinder, model, glm::vec3(0.02f, 0.02f, 0.75f));

    // Parte superior do chapéu, aproximada da aba
    model = glm::translate(
        rotation,
        glm::vec3(0, 3.00f, 0)
    );

    model = glm::scale(model, glm::vec3(0.30f, 0.45f, 0.30f));

    DrawMesh(cylinder, model, glm::vec3(0.02f, 0.02f, 0.85f));
}

// ------------------------------------------------------------
// Desenho da cena
// ------------------------------------------------------------

void Scene0::DrawScene(float deltaTime)
{
    animationTime += deltaTime;

    // Oscilação contínua entre -45 e +45 graus.
    snowmanAngle = 45.0f * sin(animationTime * 1.5f);

    glEnable(GL_DEPTH_TEST);

    glClearColor(0.015f, 0.015f, 0.07f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 projection = glm::perspective(
        glm::radians(45.0f),
        1280.0f / 720.0f,
        0.1f,
        100.0f
    );

    glm::vec3 cameraFront;

    cameraFront.x = cos(glm::radians(cameraYaw)) *
        cos(glm::radians(cameraPitch));

    cameraFront.y = sin(glm::radians(cameraPitch));

    cameraFront.z = sin(glm::radians(cameraYaw)) *
        cos(glm::radians(cameraPitch));

    cameraFront = glm::normalize(cameraFront);

    glm::mat4 view = glm::lookAt(
        cameraPosition,
        cameraPosition + cameraFront,
        glm::vec3(0, 1, 0)
    );

    glUseProgram(shaderProgram);

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, "view"),
        1, GL_FALSE, glm::value_ptr(view)
    );

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, "projection"),
        1, GL_FALSE, glm::value_ptr(projection)
    );

    // Chão de neve
    glm::mat4 ground(1.0f);
    ground = glm::translate(ground, glm::vec3(0, -0.03f, 0));
    ground = glm::scale(ground, glm::vec3(20, 1, 20));

    DrawMesh(plane, ground, glm::vec3(0.92f, 0.90f, 1.0f));

    // Árvores ao fundo e nas laterais
    DrawTree(glm::vec3(-5, 0, -3), glm::vec3(2.0f, 5.0f, 2.0f));
    DrawTree(glm::vec3(-3, 0, -5), glm::vec3(1.6f, 4.0f, 1.6f));
    DrawTree(glm::vec3(0, 0, -6), glm::vec3(2.0f, 5.5f, 2.0f));
    DrawTree(glm::vec3(4, 0, -5), glm::vec3(1.8f, 4.5f, 1.8f));
    DrawTree(glm::vec3(6, 0, -2), glm::vec3(2.0f, 5.0f, 2.0f));
    DrawTree(glm::vec3(-6, 0, 1), glm::vec3(2.2f, 5.5f, 2.2f));

    // Boneco animado
    DrawSnowman(snowmanAngle);

    // Flocos de neve
    for (const glm::vec3& p : snowPositions)
    {
        glm::mat4 model(1.0f);

        model = glm::translate(model, p);
        model = glm::scale(model, glm::vec3(0.045f));

        DrawMesh(sphere, model, glm::vec3(1.0f));
    }
}

// ------------------------------------------------------------
// Controles
// ------------------------------------------------------------

void Scene0::ProcessSceneInput(GLFWwindow* window, float deltaTime)
{
    const float speed = 5.0f * deltaTime;
    const float sensitivity = 0.10f;

    glm::vec3 front;
    front.x = cos(glm::radians(cameraYaw)) *
        cos(glm::radians(cameraPitch));
    front.y = sin(glm::radians(cameraPitch));
    front.z = sin(glm::radians(cameraYaw)) *
        cos(glm::radians(cameraPitch));

    front = glm::normalize(front);

    glm::vec3 right = glm::normalize(
        glm::cross(front, glm::vec3(0.0f, 1.0f, 0.0f))
    );

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPosition += front * speed;

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPosition -= front * speed;

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPosition -= right * speed;

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPosition += right * speed;

    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        cameraPosition.y += speed;

    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        cameraPosition.y -= speed;

    double mouseX;
    double mouseY;

    glfwGetCursorPos(window, &mouseX, &mouseY);

    if (firstMouse)
    {
        lastMouseX = mouseX;
        lastMouseY = mouseY;
        firstMouse = false;
    }

    float offsetX = static_cast<float>(mouseX - lastMouseX);
    float offsetY = static_cast<float>(lastMouseY - mouseY);

    lastMouseX = mouseX;
    lastMouseY = mouseY;

    cameraYaw += offsetX * sensitivity;
    cameraPitch += offsetY * sensitivity;

    if (cameraPitch > 89.0f)
        cameraPitch = 89.0f;

    if (cameraPitch < -89.0f)
        cameraPitch = -89.0f;
}

void Scene0::ShowGUI()
{
    // Espaço reservado para controles ImGui, se necessário.
}
