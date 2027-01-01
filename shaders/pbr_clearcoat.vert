#version 450
layout(location = 0) in vec3 inPos;
layout(location = 1) in vec3 inNormal;
layout(location = 2) in vec4 inTangent;
layout(location = 3) in vec2 inUV;

layout(set = 0, binding = 0) uniform CameraUBO {
    mat4 viewProj;
    vec3 cameraPos;
} cam;

layout(set = 1, binding = 0) uniform ModelUBO {
    mat4 model;
} obj;

layout(location = 0) out vec3 fragWorldPos;
layout(location = 1) out vec3 fragNormal;
layout(location = 2) out vec4 fragTangent;
layout(location = 3) out vec2 fragUV;

void main() {
    vec4 wp = obj.model * vec4(inPos, 1.0);
    fragWorldPos = wp.xyz;
    fragNormal = mat3(obj.model) * inNormal;
    fragTangent = vec4(mat3(obj.model) * inTangent.xyz, inTangent.w);
    fragUV = inUV;
    gl_Position = cam.viewProj * wp;
}
