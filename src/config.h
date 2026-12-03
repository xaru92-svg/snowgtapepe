#pragma once
#include <windows.h>
#include <string>

namespace wc {
enum class QualityMode : int { Quality = 0, Balanced = 1, Performance = 2 };
struct Config {
    bool enabled = true;
    int toggleKey = VK_F11;
    int snowfallLevel = 3;       // 1=off, 2=light, 3=medium, 4=heavy
    float snowDepth = 0.60f;     // 0..1
    float refillRate = 0.012f;   // normalized depth per second
    bool universalCoverage = true;
    bool gradualRefill = true;
    bool tracksPeds = true;
    bool tracksNpcs = true;
    bool tracksVehicles = true;
    QualityMode quality = QualityMode::Balanced;
    int deformationResolution = 2048;
    int maxTrackEventsPerFrame = 48;
    float trackMaxDistance = 60.0f;
    bool blueWinterTimecycle = true;
};

bool LoadConfig(const std::wstring& path, Config& out);
}
