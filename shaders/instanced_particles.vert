#version 450
layout(location = 0) in vec3 inQuadPos;
layout(location = 1) in vec2 inUV;

// Per-instance attributes (foliage/bolts/dust/smoke/rain particles)
layout(location = 2) in vec4 iPosScale;   // xyz = pos, w = scale
layout(location = 3) in vec4 iColorLife;  // rgb = color, a = alpha/life

layout(set = 0, binding = 0) uniform CamUBO {
    mat4 viewProj;
} cam;

layout(location = 0) out vec2 fragUV;
layout(location = 1) out vec4 fragColor;

void main() {
    vec3 worldPos = iPosScale.xyz + inQuadPos * iPosScale.w;
    fragUV = inUV;
    fragColor = iColorLife;
    gl_Position = cam.viewProj * vec4(worldPos, 1.0);
}
