#ifndef SHADER_H
#define SHADER_h

#define SHADER_LEN 1024
#define LOG_LEN 1024

#include <stdbool.h>

typedef struct {
  unsigned int id;
  char vertexPath[SHADER_LEN + 1];
  char fragmentPath[SHADER_LEN + 1];
} Shader;

extern void shader_init(Shader*);
extern char* read_file();
extern void shader_use(Shader*);
extern void shader_setBool(Shader*, const char*, bool);
extern void shader_setInt(Shader*, const char*, int);
extern void shader_setFloat(Shader*, const char*, float);

#endif
