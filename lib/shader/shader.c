#include <shader/shader.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <glad/glad.h>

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

void shader_init(Shader* shader){
  unsigned int vertex, fragment;
  int success;
  char infoLog[LOG_LEN];

  char* vShaderCode = read_file(shader->vertexPath);
  if(vShaderCode == NULL){
    fprintf(stderr, "Could not open vertex shader\n");
  }

  vertex = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertex, 1, (const char* const*) &vShaderCode, NULL);
  glCompileShader(vertex);

  glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
  if(!success){
    glGetShaderInfoLog(vertex, LOG_LEN, NULL, infoLog);
    fprintf(stderr, "Error::Vertex shader compilation failed: %s\n", infoLog);
  }

  char* fShaderCode = read_file(shader->fragmentPath);
  if(fShaderCode == NULL){
    fprintf(stderr, "Could not open vertex shader\n");
  }

  fragment = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragment, 1, (const char* const*) &fShaderCode, NULL);
  glCompileShader(fragment);

  glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
  if(!success){
    glGetShaderInfoLog(fragment, LOG_LEN, NULL, infoLog);
    fprintf(stderr, "Error::Fragment shader compilation failed: %s\n", infoLog);
  }

  shader->id = glCreateProgram();
  glAttachShader(shader->id, vertex);
  glAttachShader(shader->id, fragment);
  glLinkProgram(shader->id);

  glGetProgramiv(shader->id, GL_LINK_STATUS, &success);
  if(!success){
    glGetProgramInfoLog(shader->id, LOG_LEN, NULL, infoLog);
    fprintf(stderr, "Error::Shader program linking failed: %s\n", infoLog);
  }

  free(vShaderCode);
  free(fShaderCode);
  glDeleteShader(vertex);
  glDeleteShader(fragment);
}

void shader_use(Shader* shader){
  glUseProgram(shader->id);
}

void shader_setBool(Shader* shader, const char* name, bool value){
  glUniform1i(glGetUniformLocation(shader->id, name), (int) value);
}

void shader_setInt(Shader* shader, const char* name, int value){
  glUniform1i(glGetUniformLocation(shader->id, name), value);
}

void shader_setFloat(Shader* shader, const char* name, float value){
  glUniform1f(glGetUniformLocation(shader->id, name), value);
}