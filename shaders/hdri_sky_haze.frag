#version 450
layout(location = 0) in vec3 fragDir;
layout(set = 0, binding = 0) uniform SkyUBO {
    vec3 sunDir;
    vec3 hazeColor;
    float hazeDensity;
    float exposure;
} sky;
layout(set = 1, binding = 0) uniform sampler2D uEquirectHdr;
layout(location = 0) out vec4 outColor;

const float PI = 3.14159265359;

vec2 dirToEquirect(vec3 d) {
    vec3 n = normalize(d);
    float u = atan(n.z, n.x) / (2.0 * PI) + 0.5;
    float v = acos(clamp(n.y, -1.0, 1.0)) / PI;
    return vec2(u, v);
}

void main() {
    vec3 hdr = texture(uEquirectHdr, dirToEquirect(fragDir)).rgb;
    float horizon = 1.0 - abs(normalize(fragDir).y);
    float hazeMask = clamp(pow(horizon, 2.2) * sky.hazeDensity, 0.0, 0.85);
    vec3 col = mix(hdr, sky.hazeColor, hazeMask) * sky.exposure;
    outColor = vec4(col, 1.0);
}
