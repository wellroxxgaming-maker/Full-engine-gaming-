#pragma once
#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

namespace wellroxx::fx {

struct InstanceTransform {
    float x = 0.0f, y = 0.0f, z = 0.0f;
    float scale = 1.0f;
    float yawDeg = 0.0f;
};

struct ParticleEmitterConfig {
    std::string id = "dust_spray";
    uint32_t maxCount = 512;
    float lifeSec = 1.8f;
    float velocityY = 0.6f;
    bool additiveGlow = false;
};

struct PathTraceConfig {
    bool enabled = false;        // Off by default on mobile; enable for elite preview/bake
    uint32_t sppPerFrame = 1;
    uint32_t maxBounces = 2;
    bool accumulateFrames = true;
};

struct GraphicsFxStack {
    // HDRI Sky & Haze
    std::string hdriAssetPath = "hdr/alpine_noon.hdr";
    float hdriExposure = 1.05f;
    float hazeDensity = 0.25f;
    float hazeR = 0.72f, hazeG = 0.80f, hazeB = 0.90f;

    // Water & Glass
    float waterReflectionStrength = 0.85f;
    float glassTransmission = 0.72f;
    float glassIor = 1.52f;

    // Color Grading
    float contrast = 1.06f;
    float saturation = 1.08f;
    float temperature = 0.05f;

    // Instancing, Particles & Path Tracing
    std::vector<InstanceTransform> instances;
    ParticleEmitterConfig particles{};
    PathTraceConfig pathTrace{};

    void clampForRamBudget(uint64_t availRamBytes) {
        if (availRamBytes < 2ULL * 1024ULL * 1024ULL * 1024ULL) {
            pathTrace.enabled = false;
            pathTrace.sppPerFrame = 1;
            particles.maxCount = std::min<uint32_t>(particles.maxCount, 128);
            waterReflectionStrength = std::min(waterReflectionStrength, 0.5f);
        }
    }
};

} // namespace wellroxx::fx
