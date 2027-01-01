#version 450
layout(location = 0) in vec3 fragWorldPos;
layout(location = 1) in vec3 fragNormal;
layout(location = 2) in vec2 fragUV;

layout(set = 0, binding = 0) uniform ViewUBO {
    vec3 cameraPos;
    float timeSec;
    float isGlass;     // 0.0 = water, 1.0 = glass/windshield
    float ior;         // 1.33 water, 1.52 glass
} view;

layout(set = 1, binding = 0) uniform sampler2D uEnvReflection;
layout(set = 1, binding = 1) uniform sampler2D uRippleNormal;
layout(set = 1, binding = 2) uniform sampler2D uRefractionScene;

layout(location = 0) out vec4 outColor;

void main() {
    vec2 uv1 = fragUV * 3.0 + vec2(view.timeSec * 0.04, view.timeSec * 0.02);
    vec2 uv2 = fragUV * 6.0 - vec2(view.timeSec * 0.03, -view.timeSec * 0.05);
    vec3 nRipple = (texture(uRippleNormal, uv1).xyz + texture(uRippleNormal, uv2).xyz) - 1.0;

    vec3 N = normalize(fragNormal + nRipple * (view.isGlass > 0.5 ? 0.08 : 0.45));
    vec3 V = normalize(view.cameraPos - fragWorldPos);

    float cosTheta = clamp(dot(N, V), 0.0, 1.0);
    float r0 = pow((1.0 - view.ior) / (1.0 + view.ior), 2.0);
    float fresnel = r0 + (1.0 - r0) * pow(1.0 - cosTheta, 5.0);

    vec3 R = reflect(-V, N);
    vec2 reflUV = clamp(R.xz * 0.5 + 0.5, 0.0, 1.0);
    vec3 reflCol = texture(uEnvReflection, reflUV).rgb;

    vec3 refrCol = texture(uRefractionScene, clamp(fragUV + N.xz * 0.03, 0.0, 1.0)).rgb;
    vec3 tint = (view.isGlass > 0.5) ? vec3(0.88, 0.96, 1.0) : vec3(0.12, 0.34, 0.42);

    vec3 finalCol = mix(refrCol * tint, reflCol, clamp(fresnel, 0.05, 0.95));
    outColor = vec4(finalCol, view.isGlass > 0.5 ? 0.72 : 0.92);
}
