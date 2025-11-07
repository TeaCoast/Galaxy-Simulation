#version 450

in vec3 color;

out vec4 FragColor;

uniform float seconds;

void main()
{
    FragColor = vec4(color.r, (color.g * sin(seconds + 0.5) + 1.) / 2., color.b, 1.0f);
}