#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
#include "vehicle_dynamics.hpp"

namespace wellroxx::engine {

enum class ShaderProfile { UniversalLow = 0, Ram6To8Balanced = 1, ElitePcGrade = 2 };
enum class AudioCueId { None = 0, EngineRevRamp, AirHorn, BrakeHiss, CrashImpact, SideScrape, BreathInhale, RestStopAmbient };

struct MapChunkItem {
    std::string id;
    std::string fromCity;
    std::string toCity;
    std::string roadType;
    float distanceKm = 0.0f;
    int32_t tileX = 0;
    int32_t tileZ = 0;
    uint64_t bytes = 24ULL * 1024 * 1024;
    bool resident = false;
};

struct TruckState {
    bool ignition = false;
    bool running = false;
    int wiperStage = 0;
    bool diffLock = false;
    int engineBrakeStage = 0;
    int gear = 0;
    float steeringDeg = 0.0f;
    float throttle = 0.0f;
    float brake = 0.0f;
    float rpm = 750.0f;
    float speedKmh = 0.0f;
    float enginePitchFactor = 1.0f;
    AudioCueId lastCue = AudioCueId::None;
};

class WellRoxxCore {
public:
    WellRoxxCore() { seedMap(); }

    void setShaderProfile(ShaderProfile p, uint64_t availRamBytes) {
        profile_ = p;
        if (availRamBytes >= 3ULL * 1024 * 1024 * 1024) ramBudget_ = 1024ULL * 1024 * 1024;
        else if (availRamBytes >= 1200ULL * 1024 * 1024) ramBudget_ = 512ULL * 1024 * 1024;
        else ramBudget_ = 256ULL * 1024 * 1024;
    }

    void setLanguage(const std::string& lang) { lang_ = lang; }
    void setStage(int stage) {
        if (stage != stage_) {
            for (auto& c : chunks_) c.resident = false;
            stage_ = std::clamp(stage, 1, 5);
        }
    }

    void stitchAndAssignMaterial(const std::string& id, const std::string& svg, const std::string& texPath, float hue) {
        lastId_ = id; lastSvg_ = svg; lastTex_ = texPath; lastHue_ = std::fmod(hue, 360.0f);
    }

    void streamChunks(int32_t tx, int32_t tz, int32_t radius) {
        uint64_t used = 0;
        for (auto& c : chunks_) {
            bool inside = (std::abs(c.tileX - tx) <= radius && std::abs(c.tileZ - tz) <= radius);
            if (inside && used + c.bytes <= ramBudget_) { c.resident = true; used += c.bytes; }
            else { c.resident = false; }
        }
    }

    int touchCabinHotspot(float u, float v) {
        if (u > 0.68f && v > 0.60f) { truck_.ignition = !truck_.ignition; if (!truck_.ignition) truck_.running = false; return 1; }
        if (u > 0.72f && v <= 0.60f && truck_.ignition) { truck_.running = !truck_.running; truck_.lastCue = AudioCueId::EngineRevRamp; return 2; }
        if (u > 0.60f && u <= 0.68f && v > 0.45f && v <= 0.60f) { truck_.wiperStage = (truck_.wiperStage + 1) % 4; return 3; }
        if (u > 0.50f && u <= 0.60f && v > 0.65f) { truck_.diffLock = !truck_.diffLock; return 4; }
        return 0;
    }

    void triggerCue(AudioCueId cue) {
        truck_.lastCue = cue;
        if (cue == AudioCueId::BrakeHiss) truck_.engineBrakeStage = (truck_.engineBrakeStage + 1) % 4;
    }

    void stepPhysics(float dt, float steer, float throttle, float brake, int gear) {
        dt = std::clamp(dt, 0.001f, 0.05f);
        truck_.steeringDeg = std::clamp(steer, -450.0f, 450.0f);
        truck_.throttle = std::clamp(throttle, 0.0f, 1.0f);
        truck_.brake = std::clamp(brake, 0.0f, 1.0f);
        truck_.gear = std::clamp(gear, -1, 12);

        chassis_.step(dt, truck_.throttle * 2600.0f, truck_.brake * 3200.0f + truck_.engineBrakeStage * 900.0f, truck_.diffLock);

        if (!truck_.running) {
            truck_.rpm = std::max(0.0f, truck_.rpm - 900.0f * dt);
            truck_.speedKmh = std::max(0.0f, truck_.speedKmh - 20.0f * dt);
            truck_.enginePitchFactor = 0.5f;
            return;
        }
        float accel = (truck_.gear != 0) ? truck_.throttle * 40.0f : 0.0f;
        float decel = truck_.brake * 55.0f + truck_.engineBrakeStage * 12.0f + truck_.speedKmh * 0.03f;
        truck_.speedKmh = std::clamp(truck_.speedKmh + (accel - decel) * dt, (truck_.gear < 0 ? -35.0f : 0.0f), 135.0f);
        truck_.rpm = 750.0f + std::fabs(truck_.speedKmh) * 17.0f + truck_.throttle * 1300.0f;
        truck_.enginePitchFactor = std::clamp(truck_.rpm / 1200.0f, 0.6f, 3.2f);
    }

    const TruckState& truck() const { return truck_; }

private:
    void seedMap() {
        chunks_ = {
            {"chk_gva_lau", "Geneva", "Lausanne", "normal", 80.0f, 0, 0, 24ULL * 1024 * 1024, false},
            {"chk_stu_fra", "Stuttgart", "Frankfurt", "highway", 1430.0f, 1, 0, 32ULL * 1024 * 1024, false},
            {"chk_bas_lug", "Basel", "Lugano", "four_way", 1400.0f, 0, 1, 32ULL * 1024 * 1024, false},
            {"chk_zur_mil", "Zurich", "Milano", "normal", 630.0f, 1, 1, 28ULL * 1024 * 1024, false}
        };
    }

    ShaderProfile profile_ = ShaderProfile::UniversalLow;
    std::string lang_ = "ml", lastId_, lastSvg_, lastTex_;
    float lastHue_ = 0.0f;
    int stage_ = 1;
    uint64_t ramBudget_ = 512ULL * 1024 * 1024;
    TruckState truck_{};
    physics::TruckChassisSolver chassis_{};
    std::vector<MapChunkItem> chunks_;
};

} // namespace wellroxx::engine
