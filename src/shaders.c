#include <stdio.h>
#include <stdlib.h>

#include <glad/glad.h>

#define SUCCESS 0
#define FAILURE 1
// read a file and give text and size, return success or failure
int readFile(char* filepath, char** ptext, int* psize) {
    FILE *file = fopen(filepath, "r");
    
    if (file == NULL) {
        return FAILURE; 
    }

    // get file size
    fseek(file, 0, SEEK_END);
    *psize = (int)ftell(file);
    fseek(file, 0, SEEK_SET);

    // read the file and store in text
    *ptext = malloc(*psize * sizeof(char));
    *psize = (int)fread(*ptext, 1, *psize, file);

    // cleanup
    fclose(file);

    return SUCCESS;
}

// load shader --
char* getShaderName(unsigned int shaderType) {
    switch (shaderType)
    {
    case GL_VERTEX_SHADER:
        return "vertex";
    case GL_FRAGMENT_SHADER:
        return "fragment";
    case GL_COMPUTE_SHADER:
        return "compute";
    case GL_GEOMETRY_SHADER:
        return "geometry";
    }
    return "";
}


unsigned int loadShader(char* filepath, unsigned int shaderType) {
    char* shaderText;
    int shaderTextSize;
    
    if (readFile(filepath, &shaderText, &shaderTextSize) == FAILURE) {
        printf(getShaderName(shaderType));
        printf(" shader file failed to read\n");
        exit(1);
    }
    unsigned int shader;
    shader = glCreateShader(shaderType);

    glShaderSource(shader, 1, &shaderText, &shaderTextSize);
    glCompileShader(shader);

    free(shaderText);

    return shader;
}

int validateShader(unsigned int shader, unsigned int shaderType) {
    // determine of shader compilation succeeded
    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (success)
        return SUCCESS;
    // get length of info log
    int maxLength;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &maxLength);
    // get info log
    char* infoLog = malloc(maxLength);
    glGetShaderInfoLog(shader, maxLength, NULL, infoLog);
    
    printf(getShaderName(shaderType));
    printf(" Shader Compilation Failed\n");
    printf(infoLog);
    exit(1);

    return FAILURE;
}
// -- load shader

// create shader program --
unsigned int createShaderProgram(unsigned int* shaders, int shaderCount) {
    unsigned int shaderProgram;
    shaderProgram = glCreateProgram();

    for (int i = 0; i < shaderCount; i++) {
        glAttachShader(shaderProgram, shaders[i]);
    }
    glLinkProgram(shaderProgram);

    for (int i = 0; i < shaderCount; i++) {
        glDeleteShader(shaders[i]);
    }

    return shaderProgram;
}

int validateShaderProgram(unsigned int shaderProgram) {
    int success;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (success)
        return SUCCESS;
    // get length of info log
    int maxLength;
    glGetProgramiv(shaderProgram, GL_INFO_LOG_LENGTH, &maxLength);
    // get info log
    char* infoLog = malloc(maxLength);
    glGetProgramInfoLog(shaderProgram, 1000, NULL, infoLog);
    
    printf("Shader Program Linking Failed\n");
    printf(infoLog);
    exit(1);

    return FAILURE;
}
// -- create shader program