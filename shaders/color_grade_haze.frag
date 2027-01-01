#version 300 es
precision highp float;
in vec2 vUV;
uniform sampler2D uHdrColor;
uniform float uExposure;
uniform float uContrast;
uniform float uSaturation;
uniform float uTemperature; // -1 cool .. +1 warm
uniform float uHazeMix;
uniform vec3 uHazeTint;
out vec4 fragColor;

vec3 acesToneMap(vec3 x) {
    float a = 2.51;
    float b = 0.03;
    float c = 2.43;
    float d = 0.59;
    float e = 0.14;
    return clamp((x * (a * x + b)) / (x * (c * x + d) + e), 0.0, 1.0);
}

void main() {
    vec3 col = texture(uHdrColor, vUV).rgb * uExposure;
    col = mix(col, uHazeTint, clamp(uHazeMix, 0.0, 0.8));

    col.r *= 1.0 + uTemperature * 0.08;
    col.b *= 1.0 - uTemperature * 0.08;

    float luma = dot(col, vec3(0.2126, 0.7152, 0.0722));
    col = mix(vec3(luma), col, uSaturation);
    col = (col - 0.5) * uContrast + 0.5;

    fragColor = vec4(acesToneMap(max(col, 0.0)), 1.0);
}
