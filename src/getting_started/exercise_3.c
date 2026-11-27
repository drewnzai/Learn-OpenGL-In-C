#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>

#define true 1
#define false 0

float first_triangle[] = {                       // first triangle
                          -0.9f,  -0.5f, 0.0f,   // left
                          -0.0f,  -0.5f, 0.0f,   // right
                          -0.45f, 0.5f,  0.0f};  // top

float second_triangle[] = {
    // second triangle
    0.0f,  -0.5f, 0.0f,  // left
    0.9f,  -0.5f, 0.0f,  // right
    0.45f, 0.5f,  0.0f   // top
};

char* read_file(const char*);
void framebuffer_size_callback(GLFWwindow*, int, int);
void processInput(GLFWwindow*);

int main() {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow* window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL);
  if (window == NULL) {
    printf("Failed to create GLFW Window\n");
    glfwTerminate();
    return -1;
  }

  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    printf("Failed to intialise GLAD\n");
    glfwTerminate();
    return -1;
  }

  unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);

  char* vertexShaderSource =
      read_file(PROJECT_ROOT "/shaders/common/shader_1.vert");
  if (vertexShaderSource == NULL) {
    printf("Could not open vertex shader\n");
    glfwTerminate();
    return -1;
  }

  glShaderSource(vertexShader, 1, (const char* const*)&vertexShaderSource,
                 NULL);
  glCompileShader(vertexShader);
  free(vertexShaderSource);

  int success;
  char infoLog[512];
  glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

  if (!success) {
    glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
    printf("Error! Shader compilation failed: %s\n", infoLog);
    glfwTerminate();
    return -1;
  }

  unsigned int fragmentShaders[2];
  fragmentShaders[0] = glCreateShader(GL_FRAGMENT_SHADER);

  char* fragmentShaderSource =
      read_file(PROJECT_ROOT "/shaders/common/shader_1.frag");
  if (fragmentShaderSource == NULL) {
    printf("Could not open fragment shader");
    glfwTerminate();
    return -1;
  }

  glShaderSource(fragmentShaders[0], 1,
                 (const char* const*)&fragmentShaderSource, NULL);
  glCompileShader(fragmentShaders[0]);
  free(fragmentShaderSource);

  glGetShaderiv(fragmentShaders[0], GL_COMPILE_STATUS, &success);

  if (!success) {
    glGetShaderInfoLog(fragmentShaders[0], 512, NULL, infoLog);
    printf("Error! Shader compilation failed: %s\n", infoLog);
    glfwTerminate();
    return -1;
  }

  fragmentShaders[1] = glCreateShader(GL_FRAGMENT_SHADER);

  char* fragmentShaderSource2 =
      read_file(PROJECT_ROOT "/shaders/getting_started/shader_3.frag");
  if (fragmentShaderSource2 == NULL) {
    printf("Could not open fragment shader");
    glfwTerminate();
    return -1;
  }

  glShaderSource(fragmentShaders[1], 1,
                 (const char* const*)&fragmentShaderSource2, NULL);
  glCompileShader(fragmentShaders[1]);
  free(fragmentShaderSource2);

  glGetShaderiv(fragmentShaders[1], GL_COMPILE_STATUS, &success);

  if (!success) {
    glGetShaderInfoLog(fragmentShaders[1], 512, NULL, infoLog);
    printf("Error! Shader compilation failed: %s\n", infoLog);
    glfwTerminate();
    return -1;
  }

  unsigned int shaderPrograms[2];
  shaderPrograms[0] = glCreateProgram();
  glAttachShader(shaderPrograms[0], vertexShader);
  glAttachShader(shaderPrograms[0], fragmentShaders[0]);
  glLinkProgram(shaderPrograms[0]);

  glGetProgramiv(shaderPrograms[0], GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(shaderPrograms[0], 512, NULL, infoLog);
    printf("Could link shader program: %s\n", infoLog);
    glfwTerminate();
    return -1;
  }

  shaderPrograms[1] = glCreateProgram();
  glAttachShader(shaderPrograms[1], vertexShader);
  glAttachShader(shaderPrograms[1], fragmentShaders[1]);
  glLinkProgram(shaderPrograms[1]);

  glGetProgramiv(shaderPrograms[1], GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(shaderPrograms[1], 512, NULL, infoLog);
    printf("Could link shader program: %s\n", infoLog);
    glfwTerminate();
    return -1;
  }

  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShaders[0]);
  glDeleteShader(fragmentShaders[1]);

  unsigned int VBO[2], VAO[2];

  glGenVertexArrays(2, VAO);
  glGenBuffers(2, VBO);

  glBindVertexArray(VAO[0]);
  glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
  glBufferData(GL_ARRAY_BUFFER, sizeof(first_triangle), first_triangle,
               GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);

  glBindVertexArray(VAO[1]);
  glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);
  glBufferData(GL_ARRAY_BUFFER, sizeof(second_triangle), second_triangle,
               GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);

  while (!glfwWindowShouldClose(window)) {
    processInput(window);

    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // draw first triangle
    glUseProgram(shaderPrograms[0]);
    glBindVertexArray(VAO[0]);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    // draw second triangle
    glUseProgram(shaderPrograms[1]);
    glBindVertexArray(VAO[1]);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glDeleteVertexArrays(2, VAO);
  glDeleteBuffers(2, VBO);
  glDeleteProgram(shaderPrograms[0]);
  glDeleteProgram(shaderPrograms[1]);

  printf("Terminating window\n");

  glfwTerminate();

  return 0;
}

char* read_file(const char* path) {
  FILE* file = fopen(path, "rb");
  if (file == NULL) {
    return NULL;
  }

  fseek(file, 0, SEEK_END);
  long size = ftell(file);
  rewind(file);

  char* data = malloc(size + 1);
  if (data == NULL) {
    fclose(file);
    return NULL;
  }

  size_t bytesRead = fread(data, sizeof(char), size, file);
  data[bytesRead] = '\0';

  fclose(file);
  return data;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
  glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
  } else if (glfwGetKey(window, GLFW_KEY_N) == GLFW_PRESS) {
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
  }
}
