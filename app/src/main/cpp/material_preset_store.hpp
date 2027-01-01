#pragma once

#include <fstream>
#include <sstream>
#include <string>

namespace wellroxx::presets {

struct MaterialPreset {
    std::string name = "wellroxx_default";
    std::string albedoRef = "pbr/albedo_2k.png";
    std::string normalRef = "pbr/normal_2k.png";
    float clearcoat = 0.45f;
    float roughness = 0.35f;
    float metallic = 0.15f;
    float hazeDensity = 0.25f;
    float exposure = 1.05f;
};

class MaterialPresetStore {
public:
    static bool savePreset(const std::string& filePath, const MaterialPreset& p) {
        std::ofstream out(filePath, std::ios::trunc);
        if (!out.is_open()) return false;
        out << "name=" << p.name << "\n"
            << "albedo=" << p.albedoRef << "\n"
            << "normal=" << p.normalRef << "\n"
            << "clearcoat=" << p.clearcoat << "\n"
            << "roughness=" << p.roughness << "\n"
            << "metallic=" << p.metallic << "\n"
            << "haze=" << p.hazeDensity << "\n"
            << "exposure=" << p.exposure << "\n";
        return true;
    }

    static bool loadPreset(const std::string& filePath, MaterialPreset& outPreset) {
        std::ifstream in(filePath);
        if (!in.is_open()) return false;
        std::string line;
        while (std::getline(in, line)) {
            auto eq = line.find('=');
            if (eq == std::string::npos) continue;
            std::string k = line.substr(0, eq);
            std::string v = line.substr(eq + 1);
            if (k == "name") outPreset.name = v;
            else if (k == "albedo") outPreset.albedoRef = v;
            else if (k == "normal") outPreset.normalRef = v;
            else if (k == "clearcoat") outPreset.clearcoat = std::stof(v);
            else if (k == "roughness") outPreset.roughness = std::stof(v);
            else if (k == "metallic") outPreset.metallic = std::stof(v);
            else if (k == "haze") outPreset.hazeDensity = std::stof(v);
            else if (k == "exposure") outPreset.exposure = std::stof(v);
        }
        return true;
    }
};

} // namespace wellroxx::presets
