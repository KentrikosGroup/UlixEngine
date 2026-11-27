#version 450

layout(location = 0) in vec2 in_position;
layout(location = 1) in vec4 in_color;
layout(location = 2) in float in_corner_radius;
layout(location = 3) in vec2 in_half_size;
layout(location = 4) in vec2 in_center;
layout(location = 5) in vec4 in_data;

layout(location = 0) out vec2 fragment_position;
layout(location = 1) out vec4 fragment_color;
layout(location = 2) out float fragment_corner_radius;
layout(location = 3) out vec2 fragment_half_size;
layout(location = 4) out vec2 fragment_center;
layout(location = 5) out vec4 fragment_data;

layout(push_constant) uniform pushconstant {
    mat4 projection;
} pc;

void main() {
    gl_Position = pc.projection * vec4(in_position, 0.0, 1.0);
    
    fragment_position = in_position;
    fragment_color = in_color;
    fragment_corner_radius = in_corner_radius;
    fragment_half_size = in_half_size;
    fragment_center = in_center;
    fragment_data = in_data;
}