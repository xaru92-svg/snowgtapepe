#include "config.h"
#include <algorithm>

namespace wc {
static int ReadInt(const wchar_t* section, const wchar_t* key, int fallback, const std::wstring& path) {
    return GetPrivateProfileIntW(section, key, fallback, path.c_str());
}
static float ReadFloat(const wchar_t* section, const wchar_t* key, float fallback, const std::wstring& path) {
    wchar_t value[64]{};
    wchar_t def[64]{};
    swprintf_s(def, L"%.5f", fallback);
    GetPrivateProfileStringW(section, key, def, value, 64, path.c_str());
    wchar_t* end = nullptr;
    const float parsed = wcstof(value, &end);
    return end == value ? fallback : parsed;
}

bool LoadConfig(const std::wstring& path, Config& c) {
    c.enabled = ReadInt(L"General", L"Enabled", c.enabled, path) != 0;
    c.toggleKey = ReadInt(L"General", L"ToggleKey", c.toggleKey, path);
    c.snowfallLevel = std::clamp(ReadInt(L"Snow", L"SnowfallLevel", c.snowfallLevel, path), 1, 4);
    c.snowDepth = std::clamp(ReadFloat(L"Snow", L"SnowDepth", c.snowDepth, path), 0.0f, 1.0f);
    c.refillRate = std::max(0.0f, ReadFloat(L"Snow", L"RefillRate", c.refillRate, path));
    c.universalCoverage = ReadInt(L"Snow", L"UniversalCoverage", c.universalCoverage, path) != 0;
    c.gradualRefill = ReadInt(L"Snow", L"GradualRefill", c.gradualRefill, path) != 0;
    c.tracksPeds = ReadInt(L"Tracks", L"Players", c.tracksPeds, path) != 0;
    c.tracksNpcs = ReadInt(L"Tracks", L"NPCs", c.tracksNpcs, path) != 0;
    c.tracksVehicles = ReadInt(L"Tracks", L"Vehicles", c.tracksVehicles, path) != 0;
    const int q = std::clamp(ReadInt(L"Performance", L"Mode", 1, path), 0, 2);
    c.quality = static_cast<QualityMode>(q);
    int resolution = ReadInt(L"Performance", L"DeformationResolution", c.deformationResolution, path);
    if (resolution != 1024 && resolution != 2048 && resolution != 4096) resolution = 2048;
    c.deformationResolution = resolution;
    c.maxTrackEventsPerFrame = std::clamp(ReadInt(L"Performance", L"MaxTrackEventsPerFrame", c.maxTrackEventsPerFrame, path), 4, 256);
    c.trackMaxDistance = std::clamp(ReadFloat(L"Performance", L"TrackMaxDistance", c.trackMaxDistance, path), 10.0f, 150.0f);
    c.blueWinterTimecycle = ReadInt(L"Timecycle", L"BlueWinter", 1, path) != 0;
    return true;
}
}
