#include "Scene2.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <Engine/stb_image.h>

#include <cmath>
#include <iostream>
#include <vector>

GLuint Scene2::CreateShaderProgram()
{
    const char* vertexSource = R"(
        #version 330 core

        layout(location = 0) in vec3 aPosition;
        layout(location = 1) in vec3 aNormal;
        layout(location = 2) in vec2 aTexCoord;

        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;

        uniform vec2 uvMin;
        uniform vec2 uvMax;

        out vec3 Normal;
        out vec2 TexCoord;

        void main()
        {
            Normal = mat3(transpose(inverse(model))) * aNormal;
            TexCoord = uvMin + aTexCoord * (uvMax - uvMin);

            gl_Position =
                projection * view * model * vec4(aPosition, 1.0);
        }
    )";

    const char* fragmentSource = R"(
        #version 330 core

        in vec3 Normal;
        in vec2 TexCoord;

        uniform sampler2D diffuseTexture;

        out vec4 FragColor;

        void main()
        {
            vec3 lightDirection =
                normalize(vec3(-0.5, 1.0, 0.4));

            float diffuse = max(
                dot(normalize(Normal), lightDirection),
                0.0
            );

            float lighting = 0.35 + diffuse * 0.65;
            vec3 color = texture(diffuseTexture, TexCoord).rgb;

            FragColor = vec4(color * lighting, 1.0);
        }
    )";

    auto compileShader =
        [](GLenum type, const char* source) -> GLuint
        {
            GLuint shader = glCreateShader(type);

            glShaderSource(shader, 1, &source, nullptr);
            glCompileShader(shader);

            GLint success = 0;
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

            if (!success)
            {
                char log[1024] = {};
                glGetShaderInfoLog(shader, 1024, nullptr, log);

                std::cerr << "Erro ao compilar shader: "
                    << log << std::endl;
            }

            return shader;
        };

    GLuint vertexShader =
        compileShader(GL_VERTEX_SHADER, vertexSource);

    GLuint fragmentShader =
        compileShader(GL_FRAGMENT_SHADER, fragmentSource);

    GLuint program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    GLint success = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success)
    {
        char log[1024] = {};
        glGetProgramInfoLog(program, 1024, nullptr, log);

        std::cerr << "Erro ao linkar shader: "
            << log << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}

GLuint Scene2::LoadTexture(const char* filename)
{
    int width = 0;
    int height = 0;
    int channels = 0;

    stbi_set_flip_vertically_on_load(true);

    unsigned char* data = stbi_load(
        filename,
        &width,
        &height,
        &channels,
        0
    );

    if (!data)
    {
        std::cerr << "Nao foi possivel carregar a textura: "
            << filename << std::endl;

        return 0;
    }

    GLenum format = GL_RGB;

    if (channels == 1)
        format = GL_RED;
    else if (channels == 4)
        format = GL_RGBA;

    GLuint texture = 0;

    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        format,
        width,
        height,
        0,
        format,
        GL_UNSIGNED_BYTE,
        data
    );

    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_S,
        GL_REPEAT
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_T,
        GL_REPEAT
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR_MIPMAP_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    stbi_image_free(data);

    return texture;
}

void Scene2::CreateCube()
{
    std::vector<Vertex> vertices;

    auto addFace =
        [&vertices](
            const glm::vec3& a,
            const glm::vec3& b,
            const glm::vec3& c,
            const glm::vec3& d,
            const glm::vec3& normal)
        {
            vertices.push_back({ a, normal, {0.0f, 0.0f} });
            vertices.push_back({ b, normal, {1.0f, 0.0f} });
            vertices.push_back({ c, normal, {1.0f, 1.0f} });

            vertices.push_back({ a, normal, {0.0f, 0.0f} });
            vertices.push_back({ c, normal, {1.0f, 1.0f} });
            vertices.push_back({ d, normal, {0.0f, 1.0f} });
        };

    addFace(
        { -0.5f, -0.5f,  0.5f },
        { 0.5f, -0.5f,  0.5f },
        { 0.5f,  0.5f,  0.5f },
        { -0.5f,  0.5f,  0.5f },
        { 0, 0, 1 }
    );

    addFace(
        { 0.5f, -0.5f, -0.5f },
        { -0.5f, -0.5f, -0.5f },
        { -0.5f,  0.5f, -0.5f },
        { 0.5f,  0.5f, -0.5f },
        { 0, 0, -1 }
    );

    addFace(
        { -0.5f, -0.5f, -0.5f },
        { -0.5f, -0.5f,  0.5f },
        { -0.5f,  0.5f,  0.5f },
        { -0.5f,  0.5f, -0.5f },
        { -1, 0, 0 }
    );

    addFace(
        { 0.5f, -0.5f,  0.5f },
        { 0.5f, -0.5f, -0.5f },
        { 0.5f,  0.5f, -0.5f },
        { 0.5f,  0.5f,  0.5f },
        { 1, 0, 0 }
    );

    addFace(
        { -0.5f, 0.5f,  0.5f },
        { 0.5f, 0.5f,  0.5f },
        { 0.5f, 0.5f, -0.5f },
        { -0.5f, 0.5f, -0.5f },
        { 0, 1, 0 }
    );

    addFace(
        { -0.5f, -0.5f, -0.5f },
        { 0.5f, -0.5f, -0.5f },
        { 0.5f, -0.5f,  0.5f },
        { -0.5f, -0.5f,  0.5f },
        { 0, -1, 0 }
    );

    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);

    glBindVertexArray(cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);

    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, position)
    );

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(
        1,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, normal)
    );

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(
        2,
        2,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, texCoord)
    );

    glBindVertexArray(0);
}

Scene2::Scene2()
{
    shaderProgram = CreateShaderProgram();
    CreateCube();

    grassTexture =
        LoadTexture("Scenes/Scene2/grass.bmp");

    crateTexture =
        LoadTexture("Scenes/Scene2/CRATE.bmp");

    houseTexture =
        LoadTexture("Scenes/Scene2/CasaAtlas.jpg");
}

Scene2::~Scene2()
{
    if (cubeVAO)
        glDeleteVertexArrays(1, &cubeVAO);

    if (cubeVBO)
        glDeleteBuffers(1, &cubeVBO);

    if (shaderProgram)
        glDeleteProgram(shaderProgram);

    DestroyTexture(grassTexture);
    DestroyTexture(crateTexture);
    DestroyTexture(houseTexture);
}

void Scene2::DestroyTexture(GLuint& texture)
{
    if (texture)
        glDeleteTextures(1, &texture);

    texture = 0;
}

void Scene2::DrawBox(
    const glm::vec3& position,
    const glm::vec3& scale,
    GLuint texture,
    const glm::vec2& uvMin,
    const glm::vec2& uvMax,
    float rotationZ
)
{
    if (!texture)
        return;

    glm::mat4 model(1.0f);

    model = glm::translate(model, position);

    if (rotationZ != 0.0f)
    {
        model = glm::rotate(
            model,
            glm::radians(rotationZ),
            glm::vec3(0.0f, 0.0f, 1.0f)
        );
    }

    model = glm::scale(model, scale);

    glUseProgram(shaderProgram);

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, "model"),
        1,
        GL_FALSE,
        glm::value_ptr(model)
    );

    glUniform2fv(
        glGetUniformLocation(shaderProgram, "uvMin"),
        1,
        glm::value_ptr(uvMin)
    );

    glUniform2fv(
        glGetUniformLocation(shaderProgram, "uvMax"),
        1,
        glm::value_ptr(uvMax)
    );

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);

    glUniform1i(
        glGetUniformLocation(shaderProgram, "diffuseTexture"),
        0
    );

    glBindVertexArray(cubeVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}

void Scene2::DrawScene(float deltaTime)
{
    (void)deltaTime;

    glEnable(GL_DEPTH_TEST);

    glClearColor(0.02f, 0.02f, 0.02f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 projection = glm::perspective(
        glm::radians(45.0f),
        1280.0f / 720.0f,
        0.1f,
        100.0f
    );

    glm::vec3 front;

    front.x = cos(glm::radians(cameraYaw)) *
        cos(glm::radians(cameraPitch));

    front.y = sin(glm::radians(cameraPitch));

    front.z = sin(glm::radians(cameraYaw)) *
        cos(glm::radians(cameraPitch));

    front = glm::normalize(front);

    glm::mat4 view = glm::lookAt(
        cameraPosition,
        cameraPosition + front,
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    glUseProgram(shaderProgram);

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, "view"),
        1,
        GL_FALSE,
        glm::value_ptr(view)
    );

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, "projection"),
        1,
        GL_FALSE,
        glm::value_ptr(projection)
    );

    const glm::vec2 wallMin(0.00f, 0.00f);
    const glm::vec2 wallMax(1.00f, 0.50f);

    const glm::vec2 roofMin(0.50f, 0.50f);
    const glm::vec2 roofMax(1.00f, 1.00f);

    // Terreno
    DrawBox(
        glm::vec3(0.0f, -0.25f, 0.0f),
        glm::vec3(24.0f, 0.5f, 20.0f),
        grassTexture
    );

    // Corpo da casa
    DrawBox(
        glm::vec3(0.0f, 2.5f, -3.0f),
        glm::vec3(9.0f, 5.0f, 5.0f),
        houseTexture,
        wallMin,
        wallMax
    );

    // Telhado inclinado
    DrawBox(
        glm::vec3(-2.35f, 5.45f, -3.0f),
        glm::vec3(5.2f, 0.35f, 5.8f),
        houseTexture,
        roofMin,
        roofMax,
        12.0f
    );

    DrawBox(
        glm::vec3(2.35f, 5.45f, -3.0f),
        glm::vec3(5.2f, 0.35f, 5.8f),
        houseTexture,
        roofMin,
        roofMax,
        -12.0f
    );

    // Porta
    DrawBox(
        glm::vec3(0.0f, 1.25f, -5.53f),
        glm::vec3(1.4f, 2.5f, 0.08f),
        houseTexture,
        glm::vec2(0.19f, 0.50f),
        glm::vec2(0.34f, 0.79f)
    );

    // Caixas
    DrawBox(
        glm::vec3(6.0f, 0.75f, -2.0f),
        glm::vec3(1.5f),
        crateTexture
    );

    DrawBox(
        glm::vec3(7.5f, 0.75f, -2.0f),
        glm::vec3(1.5f),
        crateTexture
    );

    DrawBox(
        glm::vec3(6.75f, 2.25f, -2.0f),
        glm::vec3(1.5f),
        crateTexture
    );

    DrawBox(
        glm::vec3(6.0f, 0.75f, 0.0f),
        glm::vec3(1.5f),
        crateTexture
    );

    DrawBox(
        glm::vec3(7.5f, 0.75f, 0.0f),
        glm::vec3(1.5f),
        crateTexture
    );
}

void Scene2::ProcessSceneInput(
    GLFWwindow* window,
    float deltaTime
)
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
        glm::cross(
            front,
            glm::vec3(0.0f, 1.0f, 0.0f)
        )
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

    double mouseX = 0.0;
    double mouseY = 0.0;

    glfwGetCursorPos(window, &mouseX, &mouseY);

    if (firstMouse)
    {
        lastMouseX = mouseX;
        lastMouseY = mouseY;
        firstMouse = false;
    }

    float offsetX =
        static_cast<float>(mouseX - lastMouseX);

    float offsetY =
        static_cast<float>(lastMouseY - mouseY);

    lastMouseX = mouseX;
    lastMouseY = mouseY;

    cameraYaw += offsetX * sensitivity;
    cameraPitch += offsetY * sensitivity;

    if (cameraPitch > 89.0f)
        cameraPitch = 89.0f;

    if (cameraPitch < -89.0f)
        cameraPitch = -89.0f;
}

void Scene2::ShowGUI()
{
}