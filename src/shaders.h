#include <stdio.h>
#include <stdlib.h>

#include <glad/glad.h>

#ifndef SHADERS_H
#define SHADERS_H

#define SUCCESS 0
#define FAILURE 1

unsigned int loadShader(char* filepath, unsigned int shaderType);
int validateShader(unsigned int shader, unsigned int shaderType);

unsigned int createShaderProgram(unsigned int* shaders, int shaderCount);
int validateShaderProgram(unsigned int shaderProgram);

#endif