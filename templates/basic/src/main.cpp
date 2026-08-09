#include <cmath>
#include <iostream>

#include "../include/glad/glad.h"
#include <SDL2/SDL.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// ============================================================
// Shaders
// ============================================================

const char *vertexShaderSource = R"(
#version 330 core

layout (location = 0) in vec3 aPosition;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position =
        projection *
        view *
        model *
        vec4(aPosition, 1.0);
}
)";

const char *fragmentShaderSource = R"(
#version 330 core

out vec4 FragColor;

void main()
{
    FragColor = vec4(
        0.2,
        0.7,
        1.0,
        1.0
    );
}
)";

// ============================================================
// Compile Shader
// ============================================================

GLuint compileShader(GLenum type, const char *source) {
  GLuint shader = glCreateShader(type);

  glShaderSource(shader, 1, &source, nullptr);

  glCompileShader(shader);

  GLint success;

  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

  if (!success) {
    char infoLog[512];

    glGetShaderInfoLog(shader, 512, nullptr, infoLog);

    std::cerr << "Shader compilation failed:\n" << infoLog << '\n';
  }

  return shader;
}

// ============================================================
// Create Shader Program
// ============================================================

GLuint createShaderProgram() {
  GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexShaderSource);

  GLuint fragmentShader =
      compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

  GLuint program = glCreateProgram();

  glAttachShader(program, vertexShader);

  glAttachShader(program, fragmentShader);

  glLinkProgram(program);

  GLint success;

  glGetProgramiv(program, GL_LINK_STATUS, &success);

  if (!success) {
    char infoLog[512];

    glGetProgramInfoLog(program, 512, nullptr, infoLog);

    std::cerr << "Shader linking failed:\n" << infoLog << '\n';
  }

  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);

  return program;
}

// ============================================================
// MAIN
// ============================================================

int main() {
  // ========================================================
  // SDL
  // ========================================================

  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    std::cerr << "SDL_Init failed: " << SDL_GetError() << '\n';

    return 1;
  }

  // ========================================================
  // OpenGL 3.3 Core
  // ========================================================

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

  // ========================================================
  // Window
  // ========================================================

  SDL_Window *window =
      SDL_CreateWindow("3D Creator - Cube Example", SDL_WINDOWPOS_CENTERED,
                       SDL_WINDOWPOS_CENTERED, 1280, 720,
                       SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

  if (!window) {
    std::cerr << "Window creation failed: " << SDL_GetError() << '\n';

    SDL_Quit();

    return 1;
  }

  // ========================================================
  // OpenGL Context
  // ========================================================

  SDL_GLContext context = SDL_GL_CreateContext(window);

  if (!context) {
    std::cerr << "OpenGL context creation failed: " << SDL_GetError() << '\n';

    SDL_DestroyWindow(window);
    SDL_Quit();

    return 1;
  }

  // ========================================================
  // GLAD
  // ========================================================

  if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
    std::cerr << "Failed to initialize GLAD\n";

    SDL_GL_DeleteContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 1;
  }

  SDL_GL_SetSwapInterval(1);

  std::cout << "OpenGL version: " << glGetString(GL_VERSION) << '\n';

  std::cout << "Renderer: " << glGetString(GL_RENDERER) << '\n';

  // ========================================================
  // Depth Testing
  // ========================================================

  glEnable(GL_DEPTH_TEST);

  // ========================================================
  // Cube Vertices
  //
  // Each face has its own vertices so every face can be
  // rendered correctly.
  // ========================================================

  float vertices[] = {
      // Front
      -0.5f, -0.5f, 0.5f, 0.5f, -0.5f, 0.5f, 0.5f, 0.5f, 0.5f,

      0.5f, 0.5f, 0.5f, -0.5f, 0.5f, 0.5f, -0.5f, -0.5f, 0.5f,

      // Back
      -0.5f, -0.5f, -0.5f, -0.5f, 0.5f, -0.5f, 0.5f, 0.5f, -0.5f,

      0.5f, 0.5f, -0.5f, 0.5f, -0.5f, -0.5f, -0.5f, -0.5f, -0.5f,

      // Left
      -0.5f, 0.5f, 0.5f, -0.5f, 0.5f, -0.5f, -0.5f, -0.5f, -0.5f,

      -0.5f, -0.5f, -0.5f, -0.5f, -0.5f, 0.5f, -0.5f, 0.5f, 0.5f,

      // Right
      0.5f, 0.5f, 0.5f, 0.5f, -0.5f, -0.5f, 0.5f, 0.5f, -0.5f,

      0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f, 0.5f, -0.5f, 0.5f,

      // Bottom
      -0.5f, -0.5f, -0.5f, 0.5f, -0.5f, -0.5f, 0.5f, -0.5f, 0.5f,

      0.5f, -0.5f, 0.5f, -0.5f, -0.5f, 0.5f, -0.5f, -0.5f, -0.5f,

      // Top
      -0.5f, 0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f,

      0.5f, 0.5f, 0.5f, 0.5f, 0.5f, -0.5f, -0.5f, 0.5f, -0.5f};

  // ========================================================
  // VAO
  // ========================================================

  GLuint VAO;

  glGenVertexArrays(1, &VAO);

  glBindVertexArray(VAO);

  // ========================================================
  // VBO
  // ========================================================

  GLuint VBO;

  glGenBuffers(1, &VBO);

  glBindBuffer(GL_ARRAY_BUFFER, VBO);

  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  // ========================================================
  // Vertex Layout
  // ========================================================

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);

  glEnableVertexAttribArray(0);

  // ========================================================
  // Shader
  // ========================================================

  GLuint shaderProgram = createShaderProgram();

  // ========================================================
  // Projection
  // ========================================================

  glm::mat4 projection =
      glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, 0.1f, 100.0f);

  // ========================================================
  // Camera
  // ========================================================

  glm::mat4 view =
      glm::lookAt(glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3(0.0f, 0.0f, 0.0f),
                  glm::vec3(0.0f, 1.0f, 0.0f));

  // ========================================================
  // Uniform Locations
  // ========================================================

  GLint modelLocation = glGetUniformLocation(shaderProgram, "model");

  GLint viewLocation = glGetUniformLocation(shaderProgram, "view");

  GLint projectionLocation = glGetUniformLocation(shaderProgram, "projection");

  // ========================================================
  // Send Camera Matrices
  // ========================================================

  glUseProgram(shaderProgram);

  glUniformMatrix4fv(viewLocation, 1, GL_FALSE, glm::value_ptr(view));

  glUniformMatrix4fv(projectionLocation, 1, GL_FALSE,
                     glm::value_ptr(projection));

  // ========================================================
  // Game Loop
  // ========================================================

  bool running = true;

  Uint64 lastTime = SDL_GetPerformanceCounter();

  while (running) {
    // ====================================================
    // Delta Time
    // ====================================================

    Uint64 currentTime = SDL_GetPerformanceCounter();

    float deltaTime = static_cast<float>(currentTime - lastTime) /
                      static_cast<float>(SDL_GetPerformanceFrequency());

    lastTime = currentTime;

    // ====================================================
    // Events
    // ====================================================

    SDL_Event event;

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        running = false;
      }

      if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
        running = false;
      }
    }

    // ====================================================
    // Rotation
    // ====================================================

    static float rotation = 0.0f;

    rotation += 1.0f * deltaTime;

    glm::mat4 model = glm::mat4(1.0f);

    model = glm::rotate(model, rotation, glm::vec3(0.5f, 1.0f, 0.0f));

    // ====================================================
    // Clear
    // ====================================================

    glClearColor(0.03f, 0.03f, 0.05f, 1.0f);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // ====================================================
    // Draw
    // ====================================================

    glUseProgram(shaderProgram);

    glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));

    glBindVertexArray(VAO);

    glDrawArrays(GL_TRIANGLES, 0, 36);

    // ====================================================
    // Present
    // ====================================================

    SDL_GL_SwapWindow(window);
  }

  // ========================================================
  // Cleanup
  // ========================================================

  glDeleteVertexArrays(1, &VAO);

  glDeleteBuffers(1, &VBO);

  glDeleteProgram(shaderProgram);

  SDL_GL_DeleteContext(context);

  SDL_DestroyWindow(window);

  SDL_Quit();

  return 0;
}
