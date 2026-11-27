#version 450

layout(location = 0) in vec2 fragment_position;
layout(location = 1) in vec4 fragment_color;
layout(location = 2) in float fragment_corner_radius;
layout(location = 3) in vec2 fragment_half_size;
layout(location = 4) in vec2 fragment_center;
layout(location = 5) in vec4 fragment_data;

layout(binding = 0) uniform sampler2D fragment_background;

layout(location = 0) out vec4 out_color;

float rounded_box_sdf(vec2 position, vec2 bounds, float radius) {
    vec2 delta = abs(position) - bounds + radius;
    return length(max(delta, 0.0)) + min(max(delta.x, delta.y), 0.0) - radius;
}

void main() {
    vec2 local_position = fragment_position - fragment_center;
    float dist = rounded_box_sdf(local_position, fragment_half_size, fragment_corner_radius);
    float fw = fwidth(dist);
    float alpha = 1.0 - smoothstep(-fw, fw, dist);
    if (alpha < 0.001) discard;
    
    float sigma = fragment_data.x;
    int blur_radius = int(fragment_data.y);
    int taps = blur_radius * 2 + 1;
    
    if (sigma < 0.001) sigma = 5.0;
    if (blur_radius < 1) blur_radius = 15;
    taps = blur_radius * 2 + 1;
    taps = min(taps, 255);
    blur_radius = taps / 2;
    
    float weights[64];
    float total_weight = 0.0;
    for (int i = 0; i < taps; i++) {
        int offset = i - blur_radius;
        float x = float(offset);
        float w = exp(-(x * x) / (2.0 * sigma * sigma));
        weights[i] = w;
        total_weight += w;
    }
    for (int i = 0; i < taps; i++) {
        weights[i] /= total_weight;
    }
    
    vec2 screen_uv = gl_FragCoord.xy / textureSize(fragment_background, 0);
    vec2 texel_size = 1.0 / vec2(textureSize(fragment_background, 0));
    
    vec4 result = vec4(0.0);
    for (int i = 0; i < taps; i++) {
        int offset = i - blur_radius;
        vec2 uv = screen_uv + vec2(float(offset) * texel_size.x, 0.0);
        result += weights[i] * texture(fragment_background, uv);
    }
    
    vec4 final = vec4(0.0);
    for (int i = 0; i < taps; i++) {
        int offset = i - blur_radius;
        vec2 uv = screen_uv + vec2(0.0, float(offset) * texel_size.y);
        final += weights[i] * texture(fragment_background, uv);
    }
    
    vec3 final_color = final.rgb * fragment_color.rgb;
    float final_alpha = final.a * fragment_color.a * alpha;
    out_color = vec4(final_color * final_alpha, final_alpha);
}