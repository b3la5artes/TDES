#include "Scene3.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <Engine/stb_image.h>

#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>

GLuint Scene3::CreateShaderProgram()
{
    const char* vertexSource = R"(
        #version 330 core

        layout(location = 0) in vec3 aPosition;
        layout(location = 1) in vec3 aNormal;
        layout(location = 2) in vec2 aTexCoord;

        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;

        out vec3 Normal;
        out vec2 TexCoord;

        void main()
        {
            Normal =
                mat3(transpose(inverse(model))) * aNormal;

            TexCoord = aTexCoord;

            gl_Position =
                projection *
                view *
                model *
                vec4(aPosition, 1.0);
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

            vec3 color =
                texture(diffuseTexture, TexCoord).rgb;

            FragColor =
                vec4(color * lighting, 1.0);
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

                glGetShaderInfoLog(
                    shader,
                    1024,
                    nullptr,
                    log
                );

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

        glGetProgramInfoLog(
            program,
            1024,
            nullptr,
            log
        );

        std::cerr << "Erro ao linkar shader: "
            << log << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}

GLuint Scene3::LoadTexture(const char* filename)
{
    int width = 0;
    int height = 0;
    int channels = 0;

    // As coordenadas do Casa.txt usam a imagem invertida.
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

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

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

bool Scene3::LoadCasa(const char* filename)
{
    std::ifstream file(filename);

    if (!file.is_open())
    {
        std::cerr << "Nao foi possivel abrir o arquivo: "
            << filename << std::endl;

        return false;
    }

    std::vector<Vertex> vertices;

    auto readVertex =
        [&file](
            glm::vec3& position,
            glm::vec2& texCoord
            ) -> bool
        {
            float x = 0.0f;
            float y = 0.0f;
            float z = 0.0f;
            float u = 0.0f;
            float v = 0.0f;

            if (!(file >> x))
                return false;

            file.ignore(1, ',');
            file >> y;

            file.ignore(1, ',');
            file >> z;

            file.ignore(1, ',');
            file >> u;

            file.ignore(1, ',');
            file >> v;

            // Remove a vírgula depois do valor V.
            file.ignore(1, ',');

            position = glm::vec3(x, y, z);
            texCoord = glm::vec2(u, v);

            return true;
        };

    while (true)
    {
        glm::vec3 p1;
        glm::vec3 p2;
        glm::vec3 p3;

        glm::vec2 uv1;
        glm::vec2 uv2;
        glm::vec2 uv3;

        if (!readVertex(p1, uv1))
            break;

        if (!readVertex(p2, uv2))
            break;

        if (!readVertex(p3, uv3))
            break;

        glm::vec3 normal = glm::cross(
            p2 - p1,
            p3 - p1
        );

        if (glm::length(normal) > 0.0001f)
            normal = glm::normalize(normal);
        else
            normal = glm::vec3(0.0f, 1.0f, 0.0f);

        vertices.push_back({
            p1,
            normal,
            uv1
            });

        vertices.push_back({
            p2,
            normal,
            uv2
            });

        vertices.push_back({
            p3,
            normal,
            uv3
            });
    }

    if (vertices.empty())
    {
        std::cerr << "Nenhum vertice foi carregado de: "
            << filename << std::endl;

        return false;
    }

    vertexCount =
        static_cast<GLsizei>(vertices.size());

    CreateMesh(vertices);

    std::cout << "Casa carregada com "
        << vertexCount
        << " vertices." << std::endl;

    return true;
}

void Scene3::CreateMesh(
    const std::vector<Vertex>& vertices
)
{
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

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

void Scene3::CreateGround()
{
    const glm::vec3 normal(0.0f, 1.0f, 0.0f);

    const std::vector<Vertex> vertices =
    {
        {
            {-22.0f, -0.02f, -18.0f},
            normal,
            {0.0f, 0.0f}
        },
        {
            {22.0f, -0.02f, -18.0f},
            normal,
            {8.0f, 0.0f}
        },
        {
            {22.0f, -0.02f, 18.0f},
            normal,
            {8.0f, 8.0f}
        },

        {
            {-22.0f, -0.02f, -18.0f},
            normal,
            {0.0f, 0.0f}
        },
        {
            {22.0f, -0.02f, 18.0f},
            normal,
            {8.0f, 8.0f}
        },
        {
            {-22.0f, -0.02f, 18.0f},
            normal,
            {0.0f, 8.0f}
        }
    };

    groundVertexCount =
        static_cast<GLsizei>(vertices.size());

    glGenVertexArrays(1, &groundVao);
    glGenBuffers(1, &groundVbo);

    glBindVertexArray(groundVao);
    glBindBuffer(GL_ARRAY_BUFFER, groundVbo);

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

Scene3::Scene3()
{
    shaderProgram = CreateShaderProgram();

    houseTexture = LoadTexture(
        "Scenes/Scene3/CasaTex.jpg"
    );

    grassTexture = LoadTexture(
        "Scenes/Scene3/grass.bmp"
    );

    CreateGround();

    if (!LoadCasa("Scenes/Scene3/Casa.txt"))
    {
        std::cerr << "Falha ao carregar Casa.txt."
            << std::endl;
    }
}

Scene3::~Scene3()
{
    DestroyMesh();
    DestroyGround();
    DestroyTextures();

    if (shaderProgram)
        glDeleteProgram(shaderProgram);
}

void Scene3::DestroyMesh()
{
    if (vao)
        glDeleteVertexArrays(1, &vao);

    if (vbo)
        glDeleteBuffers(1, &vbo);

    vao = 0;
    vbo = 0;
}

void Scene3::DestroyGround()
{
    if (groundVao)
        glDeleteVertexArrays(1, &groundVao);

    if (groundVbo)
        glDeleteBuffers(1, &groundVbo);

    groundVao = 0;
    groundVbo = 0;
}

void Scene3::DestroyTextures()
{
    if (houseTexture)
        glDeleteTextures(1, &houseTexture);

    if (grassTexture)
        glDeleteTextures(1, &grassTexture);

    houseTexture = 0;
    grassTexture = 0;
}

void Scene3::DrawScene(float deltaTime)
{
    (void)deltaTime;

    glEnable(GL_DEPTH_TEST);

    glClearColor(
        0.02f,
        0.02f,
        0.02f,
        1.0f
    );

    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    glm::mat4 projection = glm::perspective(
        glm::radians(45.0f),
        1280.0f / 720.0f,
        0.1f,
        200.0f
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

    glm::mat4 model(1.0f);

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, "model"),
        1,
        GL_FALSE,
        glm::value_ptr(model)
    );

    glUniform1i(
        glGetUniformLocation(
            shaderProgram,
            "diffuseTexture"
        ),
        0
    );

    // Chão com grass.bmp
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, grassTexture);

    glBindVertexArray(groundVao);

    glDrawArrays(
        GL_TRIANGLES,
        0,
        groundVertexCount
    );

    // Casa com CasaTex.jpg
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, houseTexture);

    glBindVertexArray(vao);

    glDrawArrays(
        GL_TRIANGLES,
        0,
        vertexCount
    );

    glBindVertexArray(0);
}

void Scene3::ProcessSceneInput(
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

    glfwGetCursorPos(
        window,
        &mouseX,
        &mouseY
    );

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

void Scene3::ShowGUI()
{
}