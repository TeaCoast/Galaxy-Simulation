# Galaxy Simulation
## Description
Galaxy Simulation is a project I've made that uses particle spheres projected onto 2D quads in order to simulate a spiral galaxy. There are three separate cases for the project.
1. Spiral galaxy
2. Quasar galaxy
3. Array of Spheres


## How to Run
This program has only been tested on windows. Regardless of you're operating system, you should probably recompile `glfw3` and `cglm` (found in `libraries\lib`) to work with your operating system and pc. The links to their githubs can be found here:

https://github.com/glfw/glfw \
https://github.com/recp/cglm

Once that's working you can compile and run this project using `CMake`. If the file names for the libraries have changed (like from `glfw3.lib` to `libglfw3.a` if you're on linux) make sure to specify that in `CMakeLists.txt`.

Once again, there are three separate cases for the project.
1. Spiral galaxy
2. Quasar galaxy
3. Array of Spheres

For each case, a slight piece of code must be modified to run the project. For the spiral galaxy and quasar galaxy simulations, the ambient and specular strengths in the circle fragment shader must be set to `star_ambient` and `star_specular` in order to show the brightness of the stars, and the vertex initialization function in `main.c` should be `create_vertices_galaxy` for star lighting and distribution. For the array of spheres, to highlight the specular lighting, the strengths must be set to `billiard_ambient` and `billiard_specular`, and the vertex initialization function should be `create_vertices_billiard`.

The difference between the spiral and quasar simulations is setting `radius_xz` to `center` (for spiral) or `decreasing_center` (for quasar) in the circle vertex shader. 