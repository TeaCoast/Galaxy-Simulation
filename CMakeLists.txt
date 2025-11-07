cmake_minimum_required(VERSION 3.30.0)

project(VTestC)

add_executable(${PROJECT_NAME} src/glad.c src/shaders.c assets/shaders/circles/pipeline.c src/main.c)

add_library(CGLM STATIC IMPORTED)
set_target_properties(CGLM PROPERTIES IMPORTED_LOCATION ${CMAKE_SOURCE_DIR}/libraries/lib/cglm.lib )
target_link_libraries(${PROJECT_NAME} CGLM)

add_library(GLFW3 STATIC IMPORTED)
set_target_properties(GLFW3 PROPERTIES IMPORTED_LOCATION ${CMAKE_SOURCE_DIR}/libraries/lib/glfw3.lib )
target_link_libraries(${PROJECT_NAME} GLFW3)

target_include_directories(${PROJECT_NAME} PRIVATE libraries/include)
target_include_directories(${PROJECT_NAME} PRIVATE src)
target_include_directories(${PROJECT_NAME} PRIVATE assets/shaders)