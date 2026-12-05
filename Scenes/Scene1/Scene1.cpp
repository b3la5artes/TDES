
#include "Scene1.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/constants.hpp>

#include <cstdlib>
#include <ctime>
#include <iostream>

// ------------------------------------------------------------
// SHADERS
// ------------------------------------------------------------

GLuint Scene1::CreateShaderProgram()
{
    const char* vertexSource = R"(
        #version 330 core

        layout(location = 0) in vec3 aPosition;
        layout(location = 1) in vec3 aNormal;

        uniform mat4 model;
        uniform mat4 view;
        uniform mat4 projection;

        out vec3 Normal;

        void main()
        {
            Normal = mat3(transpose(inverse(model))) * aNormal;

            gl_Position =
                projection * view * model * vec4(aPosition, 1.0);
        }
    )";

    const char* fragmentSource = R"(
        #version 330 core

        in vec3 Normal;

        uniform vec3 objectColor;

        out vec4 FragColor;

        void main()
        {
            vec3 lightDirection = normalize(vec3(-0.5, 1.0, 0.5));

            float diffuse = max(
                dot(normalize(Normal), lightDirection),
                0.0
            );

            float ambient = 0.35;

            vec3 finalColor =
                objectColor * (ambient + diffuse * 0.65);

            FragColor = vec4(finalColor, 1.0);
        }
    )";

    auto compileShader = [](GLenum type, const char* source) -> GLuint
        {
            GLuint shader = glCreateShader(type);

            glShaderSource(shader, 1, &source, nullptr);
            glCompileShader(shader);

            GLint success;
            glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

            if (!success)
            {
                char log[1024];
                glGetShaderInfoLog(shader, 1024, nullptr, log);
                std::cerr << "Erro no shader: " << log << std::endl;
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

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success)
    {
        char log[1024];
        glGetProgramInfoLog(program, 1024, nullptr, log);
        std::cerr << "Erro ao linkar programa: " << log << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}

// ------------------------------------------------------------
// CRIAR CUBO
// ------------------------------------------------------------

void Scene1::CreateCube()
{
    // Cada face possui sua própria normal.
    const std::vector<Vertex> vertices =
    {
        // Frente
        {{-0.5f,-0.5f, 0.5f},{0,0,1}},
        {{ 0.5f,-0.5f, 0.5f},{0,0,1}},
        {{ 0.5f, 0.5f, 0.5f},{0,0,1}},
        {{-0.5f,-0.5f, 0.5f},{0,0,1}},
        {{ 0.5f, 0.5f, 0.5f},{0,0,1}},
        {{-0.5f, 0.5f, 0.5f},{0,0,1}},

        // Trás
        {{ 0.5f,-0.5f,-0.5f},{0,0,-1}},
        {{-0.5f,-0.5f,-0.5f},{0,0,-1}},
        {{-0.5f, 0.5f,-0.5f},{0,0,-1}},
        {{ 0.5f,-0.5f,-0.5f},{0,0,-1}},
        {{-0.5f, 0.5f,-0.5f},{0,0,-1}},
        {{ 0.5f, 0.5f,-0.5f},{0,0,-1}},

        // Esquerda
        {{-0.5f,-0.5f,-0.5f},{-1,0,0}},
        {{-0.5f,-0.5f, 0.5f},{-1,0,0}},
        {{-0.5f, 0.5f, 0.5f},{-1,0,0}},
        {{-0.5f,-0.5f,-0.5f},{-1,0,0}},
        {{-0.5f, 0.5f, 0.5f},{-1,0,0}},
        {{-0.5f, 0.5f,-0.5f},{-1,0,0}},

        // Direita
        {{0.5f,-0.5f, 0.5f},{1,0,0}},
        {{0.5f,-0.5f,-0.5f},{1,0,0}},
        {{0.5f, 0.5f,-0.5f},{1,0,0}},
        {{0.5f,-0.5f, 0.5f},{1,0,0}},
        {{0.5f, 0.5f,-0.5f},{1,0,0}},
        {{0.5f, 0.5f, 0.5f},{1,0,0}},

        // Cima
        {{-0.5f,0.5f, 0.5f},{0,1,0}},
        {{ 0.5f,0.5f, 0.5f},{0,1,0}},
        {{ 0.5f,0.5f,-0.5f},{0,1,0}},
        {{-0.5f,0.5f, 0.5f},{0,1,0}},
        {{ 0.5f,0.5f,-0.5f},{0,1,0}},
        {{-0.5f,0.5f,-0.5f},{0,1,0}},

        // Baixo
        {{-0.5f,-0.5f,-0.5f},{0,-1,0}},
        {{ 0.5f,-0.5f,-0.5f},{0,-1,0}},
        {{ 0.5f,-0.5f, 0.5f},{0,-1,0}},
        {{-0.5f,-0.5f,-0.5f},{0,-1,0}},
        {{ 0.5f,-0.5f, 0.5f},{0,-1,0}},
        {{-0.5f,-0.5f, 0.5f},{0,-1,0}}
    };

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
}

// ------------------------------------------------------------
// CONSTRUTOR
// ------------------------------------------------------------

Scene1::Scene1()
{
    static bool randomInitialized = false;

    if (!randomInitialized)
    {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        randomInitialized = true;
    }

    shaderProgram = CreateShaderProgram();
    CreateCube();

    ResetSimulation();
}

// ------------------------------------------------------------
// DESTRUTOR
// ------------------------------------------------------------

Scene1::~Scene1()
{
    if (cubeVAO)
        glDeleteVertexArrays(1, &cubeVAO);

    if (cubeVBO)
        glDeleteBuffers(1, &cubeVBO);

    if (shaderProgram)
        glDeleteProgram(shaderProgram);
}

// ------------------------------------------------------------
// VERIFICAR SE TODAS AS PILHAS ESTÃO CHEIAS
// ------------------------------------------------------------

bool Scene1::AllStacksFull() const
{
    for (int i = 0; i < NUM_PILHAS; i++)
    {
        if (pilhas[i].size() < MAX_CUBOS)
            return false;
    }

    return true;
}

// ------------------------------------------------------------
// REINICIAR SIMULAÇÃO
// ------------------------------------------------------------

void Scene1::ResetSimulation()
{
    for (int i = 0; i < NUM_PILHAS; i++)
        pilhas[i].clear();

    totalCubos = 0;
}

// ------------------------------------------------------------
// GERAR CUBO ALEATÓRIO
// ------------------------------------------------------------

void Scene1::GenerateRandomCube()
{
    // Lista das pilhas que ainda possuem espaço.
    std::vector<int> availableStacks;

    for (int i = 0; i < NUM_PILHAS; i++)
    {
        if (pilhas[i].size() < MAX_CUBOS)
            availableStacks.push_back(i);
    }

    if (availableStacks.empty())
        return;

    // Escolher uma pilha aleatória disponível.
    int randomIndex = std::rand() % availableStacks.size();

    int selectedStack = availableStacks[randomIndex];

    // Gerar uma cor aleatória.
    glm::vec3 randomColor(
        static_cast<float>(std::rand() % 256) / 255.0f,
        static_cast<float>(std::rand() % 256) / 255.0f,
        static_cast<float>(std::rand() % 256) / 255.0f
    );

    Cube newCube;
    newCube.color = randomColor;

    // Inserir o cubo no topo da pilha.
    pilhas[selectedStack].push_back(newCube);

    totalCubos++;
}

// ------------------------------------------------------------
// DESENHAR UM CUBO
// ------------------------------------------------------------

void Scene1::DrawCube(
    const glm::vec3& position,
    const glm::vec3& scale,
    const glm::vec3& color
)
{
    glm::mat4 model(1.0f);

    model = glm::translate(model, position);
    model = glm::scale(model, scale);

    glUseProgram(shaderProgram);

    glUniformMatrix4fv(
        glGetUniformLocation(shaderProgram, "model"),
        1,
        GL_FALSE,
        glm::value_ptr(model)
    );

    glUniform3fv(
        glGetUniformLocation(shaderProgram, "objectColor"),
        1,
        glm::value_ptr(color)
    );

    glBindVertexArray(cubeVAO);

    glDrawArrays(GL_TRIANGLES, 0, 36);

    glBindVertexArray(0);
}

// ------------------------------------------------------------
// DESENHAR A CENA
// ------------------------------------------------------------

void Scene1::DrawScene(float deltaTime)
{
    spawnTimer += deltaTime;

    // Um cubo novo a cada segundo.
    while (spawnTimer >= 1.0f)
    {
        spawnTimer -= 1.0f;

        // Se todas estiverem cheias, reinicia.
        if (AllStacksFull())
            ResetSimulation();

        GenerateRandomCube();
    }

    glEnable(GL_DEPTH_TEST);

    glClearColor(0.02f, 0.02f, 0.02f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::mat4 projection = glm::perspective(
        glm::radians(45.0f),
        1280.0f / 720.0f,
        0.1f,
        100.0f
    );

    glm::mat4 view = glm::lookAt(
        cameraPosition,
        glm::vec3(0.0f, 4.0f, 0.0f),
        glm::vec3(0, 1, 0)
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

    // Base onde as pilhas ficam apoiadas.
    DrawCube(
        glm::vec3(0.0f, -0.15f, 0.0f),
        glm::vec3(9.0f, 0.3f, 2.5f),
        glm::vec3(0.25f, 0.25f, 0.25f)
    );

    // Desenhar as cinco pilhas.
    for (int i = 0; i < NUM_PILHAS; i++)
    {
        float xPosition = (i - 2) * 1.5f;

        for (int j = 0; j < static_cast<int>(pilhas[i].size()); j++)
        {
            // Cada cubo possui tamanho 1.
            // O centro do cubo fica 0.5 acima da base
            // e cada novo cubo sobe exatamente uma unidade.
            glm::vec3 position(
                xPosition,
                j + 0.5f,
                0.0f
            );

            DrawCube(
                position,
                glm::vec3(1.0f),
                pilhas[i][j].color
            );
        }
    }
}

// ------------------------------------------------------------
// CONTROLES
// ------------------------------------------------------------

void Scene1::ProcessSceneInput(
    GLFWwindow* window,
    float deltaTime
)
{
    float speed = 5.0f * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        cameraPosition.z -= speed;

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        cameraPosition.z += speed;

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        cameraPosition.x -= speed;

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        cameraPosition.x += speed;

    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
        cameraPosition.y += speed;

    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
        cameraPosition.y -= speed;

    // Tecla R reinicia manualmente.
    static bool rWasPressed = false;

    bool rPressed =
        glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS;

    if (rPressed && !rWasPressed)
        ResetSimulation();

    rWasPressed = rPressed;
}

// ------------------------------------------------------------
// GUI
// ------------------------------------------------------------

void Scene1::ShowGUI()
{
    // A interface ImGui pode ser adicionada aqui.
}
