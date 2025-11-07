#version 450

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

in vec3 frag_center;
in float frag_radius;
in vec3 frag_color;
in vec3 normal_front;
in vec3 normal_up;
in vec3 normal_right;

in vec2 coordinate;

out vec4 FragColor;

uniform vec3 camera_pos;
uniform vec3 camera_right;

vec3 object_color = vec3(1., 0.5, 1.);

vec3 light_color = vec3(1., 1., 1.);
vec3 light_pos = vec3(1., 1., 1.);


const float billiard_ambient = 0.5;
const float billiard_specular = 4.5;

const float star_ambient = 1.0;
const float star_specular = 0.0;

float ambient_strength = star_ambient;
float specular_strength = star_specular;

float fastSqrt(float x) {
    return x * inversesqrt(x);
}

void main()
{   
    float dist2D_squared = pow(coordinate.x, 2) + pow(coordinate.y, 2);
    if (dist2D_squared > 1.)
        discard;

    float z = fastSqrt(1. - dist2D_squared);

    vec3 normal = normal_front*z + normal_up*coordinate.x + normal_right*coordinate.y;

    vec3 position = frag_center + normal * frag_radius;

    vec3 ambient = ambient_strength * light_color;
    vec3 actual_light_dir = normalize(position - light_pos);
    
    float diff = max(dot(normal, actual_light_dir), 0.0);
    vec3 diffuse = diff * light_color;
    
    vec3 view_dir = normalize(camera_pos - position);
    vec3 reflect_dir = reflect(actual_light_dir, normal);

    float spec = pow(max(dot(view_dir, reflect_dir), 0.0), 64);
    vec3 specular = specular_strength * spec * light_color;

    vec3 result = (ambient + diffuse + specular) * frag_color;

    FragColor = vec4(result, 1.0);
}