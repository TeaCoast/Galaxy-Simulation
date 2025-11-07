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
    float time;
};

// gets the shader program, compiling the shaders and linking them
unsigned int circ_getShaderProgram() {
    unsigned int vertexShader = loadShader("assets/shaders/circles/vert.glsl", GL_VERTEX_SHADER);
    validateShader(vertexShader, GL_VERTEX_SHADER);
    
    unsigned int fragmentShader = loadShader("assets/shaders/circles/frag.glsl", GL_FRAGMENT_SHADER);
    validateShader(fragmentShader, GL_FRAGMENT_SHADER);

    // create shader program
    unsigned int shaders[] = {vertexShader, fragmentShader};
    unsigned int shaderProgram = createShaderProgram(shaders, 2);
    validateShaderProgram(shaderProgram);
    return shaderProgram;
}

// sets the vertex attribute pointers to link to shader
// make sure both the VAO and VBO are bound by this point
int circ_setVertexPointers() {
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(circ_Vertex), (void*)offsetof(circ_Vertex, center));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(circ_Vertex), (void*)offsetof(circ_Vertex, radius));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(circ_Vertex), (void*)offsetof(circ_Vertex, color));
    glEnableVertexAttribArray(2);

    glVertexAttribDivisor(0, 1);
    glVertexAttribDivisor(1, 1);
    glVertexAttribDivisor(2, 1);
 
    return 0;
}

// gets the uniform pointers
int circ_getUniformPointers(unsigned int shaderProgram, int* modelPointer, int* viewPointer, int* projectionPointer, int* cameraPosPointer, int* cameraRightPointer, int* timePointer) {
    *modelPointer = glGetUniformLocation(shaderProgram, "model");
    *viewPointer = glGetUniformLocation(shaderProgram, "view");
    *projectionPointer = glGetUniformLocation(shaderProgram, "projection");
    *cameraPosPointer = glGetUniformLocation(shaderProgram, "camera_pos");
    *cameraRightPointer = glGetUniformLocation(shaderProgram, "camera_right");
    *timePointer = glGetUniformLocation(shaderProgram, "time");
    return 0;
}