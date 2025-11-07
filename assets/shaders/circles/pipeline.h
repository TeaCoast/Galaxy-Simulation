#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#include <glad/glad.h>
#include <cglm/cglm.h>

#include <shaders.h>

typedef struct circ_Vertex circ_Vertex;
struct circ_Vertex {
    vec3 center;
    float radius;
    vec3 color;
};

typedef struct circ_Uniforms circ_Uniforms;
struct circ_Uniforms {
    mat4 model;
    mat4 view;
    mat4 projection;
    vec3 camera_pos;
    vec3 camera_right;
};

unsigned int circ_getShaderProgram();
int circ_setVertexPointers();
circ_getUniformPointers(unsigned int shaderProgram, int* modelPointer, int* viewPointer, int* projectionPointer, int* cameraPosPointer, int* cameraRightPointer, int* timePointer);