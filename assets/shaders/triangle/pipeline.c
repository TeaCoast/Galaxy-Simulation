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

// gets the shader program, compiling the shaders and linking them
unsigned int tri_getShaderProgram() {
    unsigned int vertexShader = loadShader("assets/shaders/triangle/vert.glsl", GL_VERTEX_SHADER);
    validateShader(vertexShader, GL_VERTEX_SHADER);
    
    unsigned int fragmentShader = loadShader("assets/shaders/triangle/frag.glsl", GL_FRAGMENT_SHADER);
    validateShader(fragmentShader, GL_FRAGMENT_SHADER);

    // create shader program
    unsigned int shaders[] = {vertexShader, fragmentShader};
    unsigned int shaderProgram = createShaderProgram(shaders, 2);
    validateShaderProgram(shaderProgram);
    return shaderProgram;
}

// sets the vertex attribute pointers to link to shader
// make sure both the VAO and VBO are bound by this point
int tri_setVertexPointers() {
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(tri_Vertex), (void*)offsetof(tri_Vertex, aPos));
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(tri_Vertex), (void*)offsetof(tri_Vertex, aCol));
    glEnableVertexAttribArray(1);
    return 0;
}

// gets the uniform pointers
int tri_getUniformPointers(unsigned int shaderProgram, int *secondsPointer) {
    *secondsPointer = glGetUniformLocation(shaderProgram, "seconds");
    return 0;
}