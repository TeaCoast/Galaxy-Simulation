#version 450

layout (location = 0) in vec3 center;
layout (location = 1) in float radius;
layout (location = 2) in vec3 color; 

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform float time;
uniform vec3 camera_pos;
uniform vec3 camera_right;

out vec3 frag_center;
out float frag_radius;
out vec3 frag_color;
out vec3 normal_front;
out vec3 normal_up;
out vec3 normal_right;

out vec2 coordinate;

vec2 square[] = {
    {-1., -1.},
    {-1.,  1.},
    { 1., -1.},
    { 1.,  1.},
};

const float sqrt_gravity_mass = 3000;

void main() 
{
    vec3 decreasing_center = vec3(center.x, center.y / (pow(time, 2) + 1.), center.z);
    float radius_xz = length(center);
    float angular_delta = sqrt_gravity_mass * inversesqrt(pow(radius_xz, 3)) * time;
    float cos_pos = cos(angular_delta);
    float sin_pos = sin(angular_delta);
    vec2 rand_offset = sin(center.xz) * radius * 10.0 * 1.0/(pow(center.y/60.0, 2) + 1.0) * 0.0;
    vec3 new_center = vec3((center.x + rand_offset.x) * cos_pos - (center.z + rand_offset.y) * sin_pos, center.y / radius_xz * 50., (center.x + rand_offset.x) * sin_pos + (center.z + rand_offset.y) * cos_pos);

    vec2 corner = square[gl_VertexID];
    vec4 camera_pos_rel = view * model * vec4(new_center, 1.0);
    vec4 radius_proj = view * model * vec4(0.0, 0.0, -radius, 0.0);
    gl_Position = projection * vec4(camera_pos_rel.xy + corner * length(radius_proj), camera_pos_rel.z, camera_pos_rel.w);
    coordinate = corner;
    frag_center = new_center;

    frag_radius = radius;
    frag_color = color;

    normal_front = normalize(new_center - camera_pos);
    normal_up = normalize(cross(camera_right, normal_front));
    normal_right = cross(normal_up, normal_front);
}