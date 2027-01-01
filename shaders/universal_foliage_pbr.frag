#version 450
layout(location = 0) in vec3 fragWorldPos;
layout(location = 1) in vec3 fragNormal;
layout(location = 2) in vec2 fragUV;

layout(set = 0, binding = 0) uniform FrameUBO {
    vec3 sunDir;
    vec3 sunColor;
    vec3 ambientColor;
    float timeSec;
} frame;

layout(set = 1, binding = 0) uniform sampler2D uAlbedo;
layout(set = 1, binding = 1) uniform sampler2D uRoughnessMetal;
layout(set = 1, binding = 2) uniform sampler2D uCanopyMask;

layout(push_constant) uniform ShaderPush {
    float foliageShadowStrength;
    float clearcoatWeight;
    float exposure;
    int qualityTier;
} cfg;

layout(location = 0) out vec4 outColor;

void main() {
    vec3 albedo = texture(uAlbedo, fragUV).rgb;
    vec3 rma = texture(uRoughnessMetal, fragUV).rgb;
    vec2 projUV = fragWorldPos.xz * 0.08 + frame.sunDir.xz * 1.35;
    float mask = texture(uCanopyMask, fract(projUV)).r;
    float canopy = (cfg.qualityTier == 0)
        ? mix(1.0, mask, cfg.foliageShadowStrength * 0.65)
        : mix(1.0, clamp(mask * 0.8 + 0.2, 0.15, 1.0), cfg.foliageShadowStrength);

    vec3 N = normalize(fragNormal);
    vec3 L = normalize(frame.sunDir);
    float ndotl = max(dot(N, L), 0.0);
    vec3 lit = albedo * (frame.ambientColor * rma.b + frame.sunColor * ndotl * canopy);
    lit += frame.sunColor * pow(ndotl, mix(16.0, 140.0, 1.0 - rma.r)) * (rma.g + cfg.clearcoatWeight * 0.4) * canopy;
    outColor = vec4(lit * cfg.exposure, 1.0);
}
