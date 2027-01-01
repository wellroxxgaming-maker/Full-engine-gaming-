#version 450
layout(location = 0) in vec3 fragWorldPos;
layout(location = 1) in vec3 fragNormal;
layout(location = 2) in vec4 fragTangent;
layout(location = 3) in vec2 fragUV;

layout(set = 0, binding = 1) uniform LightUBO {
    vec3 lightDir;
    vec3 lightColor;
    vec3 cameraPos;
} light;

layout(set = 2, binding = 0) uniform sampler2D uAlbedo;
layout(set = 2, binding = 1) uniform sampler2D uNormal;
layout(set = 2, binding = 2) uniform sampler2D uMetallic;
layout(set = 2, binding = 3) uniform sampler2D uRoughness;
layout(set = 2, binding = 4) uniform sampler2D uAO;

layout(push_constant) uniform MaterialPush {
    vec4 tint;
    float clearcoat;
    float clearcoatRoughness;
    float normalStrength;
    float aoStrength;
} matCfg;

layout(location = 0) out vec4 outColor;
const float PI = 3.14159265359;

void main() {
    vec3 albedo = texture(uAlbedo, fragUV).rgb * matCfg.tint.rgb;
    float metallic = texture(uMetallic, fragUV).r;
    float roughness = clamp(texture(uRoughness, fragUV).r, 0.04, 1.0);
    float ao = mix(1.0, texture(uAO, fragUV).r, matCfg.aoStrength);

    vec3 nMap = texture(uNormal, fragUV).xyz * 2.0 - 1.0;
    nMap.xy *= matCfg.normalStrength;
    vec3 N = normalize(fragNormal + nMap * 0.35);

    vec3 V = normalize(light.cameraPos - fragWorldPos);
    vec3 L = normalize(-light.lightDir);
    vec3 H = normalize(V + L);

    float NdotL = max(dot(N, L), 0.0);
    float NdotH = max(dot(N, H), 0.0);
    float a2 = roughness * roughness;
    float d = (NdotH * NdotH) * (a2 - 1.0) + 1.0;
    float D = a2 / (PI * d * d + 0.0001);

    vec3 F0 = mix(vec3(0.04), albedo, metallic);
    vec3 F = F0 + (1.0 - F0) * pow(clamp(1.0 - max(dot(H, V), 0.0), 0.0, 1.0), 5.0);
    vec3 spec = (D * F) / (4.0 * max(dot(N, V), 0.0) * NdotL + 0.0001);

    vec3 col = ((1.0 - metallic) * albedo / PI + spec) * light.lightColor * NdotL * ao;
    if (matCfg.clearcoat > 0.001) {
        float ccD = pow(NdotH, mix(16.0, 220.0, 1.0 - matCfg.clearcoatRoughness));
        col += light.lightColor * ccD * matCfg.clearcoat * NdotL;
    }
    outColor = vec4(col, 1.0);
}
