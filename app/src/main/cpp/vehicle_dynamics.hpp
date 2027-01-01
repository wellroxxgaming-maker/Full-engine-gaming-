#pragma once
#include <algorithm>
#include <array>
#include <cmath>

namespace wellroxx::physics {

struct WheelState {
    float compression = 0.0f;
    float prevCompression = 0.0f;
    float suspensionForce = 0.0f;
    float angularVel = 0.0f;
    bool grounded = true;
};

class TruckChassisSolver {
public:
    static constexpr int kWheelCount = 6;
    float springStiffness = 145000.0f;
    float damperRate = 18000.0f;
    float rollTorque = 0.0f;
    float pitchTorque = 0.0f;
    std::array<WheelState, kWheelCount> wheels{};

    void step(float dt, float engineTorque, float brakeTorque, bool diffLock) {
        dt = std::clamp(dt, 0.001f, 0.05f);
        for (int i = 0; i < kWheelCount; ++i) {
            auto& w = wheels[i];
            float vel = (w.compression - w.prevCompression) / dt;
            w.prevCompression = w.compression;
            w.suspensionForce = std::max(0.0f, w.compression * springStiffness + vel * damperRate);
        }

        if (diffLock) {
            float avg = (wheels[2].angularVel + wheels[3].angularVel +
                         wheels[4].angularVel + wheels[5].angularVel) * 0.25f;
            for (int i = 2; i < kWheelCount; ++i) {
                wheels[i].angularVel = wheels[i].angularVel * 0.35f + avg * 0.65f;
            }
        }

        float perWheel = engineTorque * 0.25f;
        for (int i = 2; i < kWheelCount; ++i) {
            auto& w = wheels[i];
            float net = perWheel - brakeTorque * 0.25f * (w.angularVel >= 0.0f ? 1.0f : -1.0f);
            w.angularVel = std::clamp(w.angularVel + (net / 45.0f) * dt, -40.0f, 95.0f);
        }

        rollTorque = (wheels[0].suspensionForce + wheels[2].suspensionForce) -
                     (wheels[1].suspensionForce + wheels[3].suspensionForce);
        pitchTorque = (wheels[0].suspensionForce + wheels[1].suspensionForce) -
                      (wheels[4].suspensionForce + wheels[5].suspensionForce);
    }
};

} // namespace wellroxx::physics
