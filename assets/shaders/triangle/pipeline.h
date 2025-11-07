#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#include <glad/glad.h>
#include <cglm/cglm.h>

#include <shaders.h>

typedef struct tri_Vertex tri_Vertex;
struct tri_Vertex {
    vec3 aPos;
    vec3 aCol;
};

typedef struct tri_Uniforms tri_Uniforms;
struct tri_Uniforms {
    float time;
};

unsigned int tri_getShaderProgram();
int tri_setVertexPointers();
int tri_getUniformPointers(unsigned int shaderProgram, int *secondsPointer);