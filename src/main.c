
#include <stdlib.h>
#include <stdio.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <shaders.h>
#include <circles/pipeline.h>

#define VERTEX_COUNT 400000
circ_Vertex vertices[VERTEX_COUNT];

unsigned int seed = 1000;

float rand_range(float a, float b) {
    return (b - a) * ((float) rand() / RAND_MAX) + a;
}

const float box_length = 450.f;
const float box_width = 90.f;
const float box_height = 60.f;

float min_radius = 0.2f;
float max_radius = 0.7f;

float condense(float value, float radius, float power) {
    return radius * pow(fabsf(value) / radius, power) * glm_signf(value); //  * glm_signf(value)
}

void vec3_condense(vec3 value, vec3 radius, float power) {
    for (int i = 0; i < 3; i++) {
        value[i] = condense(value[i], radius[i], power);
    }
}

void vec3_condense_3(vec3 value, vec3 radius, float p1, float p2, float p3) {
    vec3 power = {p1, p2, p3};
    for (int i = 0; i < 3; i++) {
        value[i] = condense(value[i], radius[i], power[i]);
    }
}

void vec3_condense_2(vec3 value, vec3 radius, float power, int i1, int i2) {
    value[i1] = condense(value[i1], radius[i1], power);
    value[i2] = condense(value[i2], radius[i2], power);
}

void vec3_condense_1(vec3 value, vec3 radius, float power, int i) {
    value[i] = condense(value[i], radius[i], power);
}

void vec3_neb_condense(vec3 value, vec3 radius) {
    value[0] = (-radius[0] / 2.0 / (1 + fabsf(pow(value[0] / radius[0], 2))) + radius[0] * 3 / 4) * glm_signf(value[0]);
    value[2] = (-radius[2] / 2.0 / (1 + fabsf(pow(value[2] / radius[2], 2))) + radius[2] * 3 / 4) * glm_signf(value[2]);
}

void create_vertices_galaxy() {
    srand(seed);
    vec3 box_dim = {box_width, box_height, box_length};
    for (int i = 0; i < VERTEX_COUNT; i++) {
        float color_choice = rand_range(1, 14);
        vec3 color;
        vec3 pos = {rand_range(-box_width, box_width), rand_range(-box_height, box_height), rand_range(-box_length, box_length)};
        if (1.0 <= color_choice && color_choice < 2.25) {
            vec3 blue_color = {rand_range(0.0f, 0.2f), rand_range(0.8f, 1.0f), rand_range(0.95f, 1.0f)};
            vec3_condense_3(pos, box_dim, 2, 2, 1.0/2.0);
            glm_vec3_copy(blue_color, color);
        } else if (2.25 <= color_choice && color_choice < 3.0) {
            vec3 white_color = {rand_range(0.95f, 1.0f), rand_range(0.95f, 1.0f), rand_range(0.95f, 1.0f)};
            vec3_condense_3(pos, box_dim, 4, 2, 1);
            glm_vec3_copy(white_color, color);
        } else if (3.0 <= color_choice && color_choice < 3.75) {
            vec3 red_color = {rand_range(0.95f, 1.0f), rand_range(0.0f, 0.15f), rand_range(0.0f, 0.2f)};
            vec3_condense(pos, box_dim, 4);
            glm_vec3_copy(red_color, color);
        } else if (4.25 <= color_choice && color_choice < 6.75) {
            vec3 yellow_color = {rand_range(0.95f, 1.0f), rand_range(0.6f, 1.f), rand_range(0.0f, 0.2f)};
            vec3_condense_3(pos, box_dim, 2, 4, 6);
            glm_vec3_copy(yellow_color, color);
        } else if (6.75 <= color_choice && color_choice < 7.5) {
            vec3 orange_color = {rand_range(0.95f, 1.0f), rand_range(0.15f, 0.25f), rand_range(0.0f, 0.2f)};
            vec3_condense_3(pos, box_dim, 2, 2, 8);
            glm_vec3_copy(orange_color, color);
        } else if (7.5 <= color_choice && color_choice < 9.5) {
            vec3 deep_blue_color = {rand_range(0.0f, 0.1f), rand_range(0.1f, 0.2f), rand_range(0.8f, 1.0f)};
            vec3_condense_3(pos, box_dim, 6, 2, 1.0/2.0);
            glm_vec3_copy(deep_blue_color, color);
        } else if (9.5 <= color_choice && color_choice < 12.0) {
            vec3 neb_color = {rand_range(0.3f, 0.6f), rand_range(0.1f, 0.3f), rand_range(0.2f, 0.4f)};
            vec3_neb_condense(pos, box_dim);
            vec3_condense_3(pos, box_dim, 1, 3.0/4.0, 1);
            glm_vec3_copy(neb_color, color);
        } else if (12.0 <= color_choice && color_choice < 14.0) {
            vec3 core_color = {rand_range(0.99f, 1.0f), rand_range(0.95f, 1.0f), rand_range(0.8f, 1.0f)};
            vec3_condense_3(pos, box_dim, 6, 2, 6);
            glm_vec3_divs(pos, 4, pos);
            glm_vec3_copy(core_color, color);
        }

        vertices[i] = (circ_Vertex) {
            {pos[0], pos[1], pos[2]}, 
            rand_range(min_radius, max_radius),
            {color[0], color[1], color[2]}
        };
    }
}

void create_vertices_billiard() {
    srand(seed);
    for (int i = 0; i < VERTEX_COUNT; i++) {
        vertices[i] = (circ_Vertex) {
            {rand_range(-box_width, box_width), rand_range(-box_height, box_height), rand_range(-box_length, box_length)}, 
            rand_range(min_radius, max_radius),
            {rand_range(0.0f, 1.0f), rand_range(0.0f, 1.0f), rand_range(0.0f, 1.0f)}
        };
    }
}

float yaw = 180.f;
float pitch = -45.f;
vec3 direction;

void set_dir_from_angles() {
    float yaw_rad = glm_rad(yaw);
    float pitch_rad = glm_rad(pitch);
    direction[0] = cos(yaw_rad) * cos(pitch_rad);
    direction[1] = sin(pitch_rad);
    direction[2] = sin(yaw_rad) * cos(pitch_rad);
}

vec3 cameraPos = {500.0f, 500.0f, 0.0f};
vec3 cameraFront;
vec3 cameraUp    = {0.0f, 1.0f,  0.0f};
int viewPointer;
int cameraPosPointer;
int cameraRightPointer;

float deltaTime = 0.0f;
float lastFrame = 0.0f;
float unpausedTime = 0.0f;

// glfw window functions
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
};

mat4 view;

float camera_speed = 12.5f;
int timePointer;

int paused = 1;
float delta_multiplier = 1;

void update_matrices() {
    vec3 center;
    glm_vec3_add(cameraFront, cameraPos, center);
    glm_lookat(cameraPos, center, cameraUp, view);
    glUniformMatrix4fv(viewPointer, 1, GL_FALSE, *view);
    glUniform3f(cameraPosPointer, cameraPos[0], cameraPos[1], cameraPos[2]);
    vec3 camera_right;
    glm_cross(cameraFront, cameraUp, camera_right);
    glm_cross(camera_right, cameraFront, camera_right);
    glm_normalize(camera_right);
    glUniform3f(cameraRightPointer, camera_right[0], camera_right[1], camera_right[2]);
    glUniform1f(timePointer, unpausedTime);
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_Q && action == GLFW_PRESS)
        paused = !paused;
}

void processInput(GLFWwindow *window)
{
    float speed = camera_speed * deltaTime;
    
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    vec3 delta_pos = {0.f, 0.f, 0.f};
    
    float speed_multiplier = 1.f;
    if(glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS) {
        speed_multiplier = 10.f;
    }

    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
        delta_multiplier /= 1.01;
    }
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
        delta_multiplier *= 1.01;
    }
    
    if(glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
        delta_pos[1] += speed * speed_multiplier;
    }
    if(glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) {
        delta_pos[1] -= speed * speed_multiplier;
    }
    if(glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        vec3 camera_right;
        glm_cross(cameraFront, cameraUp, camera_right);
        glm_normalize(camera_right);
        glm_vec3_mulsubs(camera_right, speed * speed_multiplier, delta_pos);
    }
    if(glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        vec3 camera_right;
        glm_cross(cameraFront, cameraUp, camera_right);
        glm_normalize(camera_right);
        glm_vec3_muladds(camera_right, speed * speed_multiplier, delta_pos);
    }
    if(glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        vec3 xy_direction = {cameraFront[0], 0.f, cameraFront[2]};
        glm_normalize(xy_direction);
        glm_vec3_muladds(xy_direction, speed * speed_multiplier, delta_pos);
    }
    if(glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) {
        vec3 xy_direction = {cameraFront[0], 0.f, cameraFront[2]};
        glm_normalize(xy_direction);
        glm_vec3_mulsubs(xy_direction, speed * speed_multiplier, delta_pos);
    }

    if(delta_pos[0] != 0.f || delta_pos[1] != 0.f || delta_pos[2] != 0.f) {
        glm_vec3_add(cameraPos, delta_pos, cameraPos);
    }
}

int firstMouse = 1;
float lastX = 400, lastY = 300;

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse == 1)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = 0;
    }
  
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; 
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.25f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw   += xoffset;
    pitch += yoffset;

    if(pitch > 89.0f)
        pitch = 89.0f;
    if(pitch < -89.0f)
        pitch = -89.0f;

    set_dir_from_angles();
    glm_normalize_to(direction, cameraFront);
}

const int width = 1920;
const int height = 1080;

int main()
{   
    // initialize glfw
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    //glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    // create window
    GLFWwindow* window = glfwCreateWindow(width, height, "Galaxy Simulation", NULL, NULL);
    if (window == NULL)
    {
        printf("Failed to create GLFW window");
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // initialize glad
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        printf("Failed to initialize GLAD");
        return -1;
    }
    
    glViewport(0, 0, width, height);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetKeyCallback(window, key_callback);

    // initialize data
    create_vertices_galaxy();

    // get and compile shaders
    unsigned int shaderProgram = circ_getShaderProgram();

    // create vertex buffers
    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    circ_setVertexPointers();

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    
    int modelPointer;
    int projectionPointer;
    circ_getUniformPointers(shaderProgram, &modelPointer, &viewPointer, &projectionPointer, &cameraPosPointer, &cameraRightPointer, &timePointer);

    set_dir_from_angles();
    glm_normalize_to(direction, cameraFront);

    mat4 proj;
    glm_perspective(glm_rad(45.0f), (float)width/(float)height, 0.1f, 5000.0f, proj);
    mat4 model;
    glm_mat4_identity(model);
    vec3 center;
    glm_vec3_add(cameraFront, cameraPos, center);
    glm_lookat(cameraPos, center, cameraUp, view);


    glBindVertexArray(VAO);
    glUseProgram(shaderProgram);


    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    
    glEnable( GL_BLEND );
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glUniformMatrix4fv(modelPointer, 1, GL_FALSE, *model);
    glUniformMatrix4fv(viewPointer, 1, GL_FALSE, *view);
    glUniformMatrix4fv(projectionPointer, 1, GL_FALSE, *proj);
    glUniform3f(cameraPosPointer, cameraPos[0], cameraPos[1], cameraPos[2]);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    

    // run mainloop
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame; 
        if(!paused) {
            unpausedTime += deltaTime * delta_multiplier;
        }
     
        processInput(window);
        update_matrices();

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        //glDrawElements(GL_TRIANGLE_STRIP, 6, GL_UNSIGNED_INT, 0);
        glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 4, sizeof(vertices)/sizeof(circ_Vertex));

        glfwPollEvents();
        glfwSwapBuffers(window);
    }  

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    
    return 0;
}