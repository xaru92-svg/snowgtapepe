#include "runtime.h"
#include "logger.h"
#include "snow_surface.h"
#include <windows.h>
#include <string>

namespace wc {
static std::wstring ModuleDirectory(HMODULE module) {
    wchar_t path[MAX_PATH]{};
    GetModuleFileNameW(module, path, MAX_PATH);
    std::wstring result(path);
    const auto slash = result.find_last_of(L"\\/");
    return slash == std::wstring::npos ? L"." : result.substr(0, slash);
}

void InitializeRuntime(HMODULE self) {
    const std::wstring dir = ModuleDirectory(self);
    InitLogger(dir + L"\\WinterCore.log");
    Config config{};
    LoadConfig(dir + L"\\WinterCore.ini", config);
    Log(L"INFO", L"Configuration loaded.");

    if (GetModuleHandleW(L"gta_sa.exe")) Log(L"INFO", L"GTA San Andreas process detected.");
    else Log(L"WARN", L"gta_sa.exe was not detected at initialization.");

    if (GetModuleHandleW(L"samp.dll")) Log(L"INFO", L"SA-MP module detected.");
    else Log(L"INFO", L"SA-MP module not detected; single-player mode assumed.");

    wchar_t line[256]{};
    swprintf_s(line,
        L"Settings: enabled=%d snowfall=%d depth=%.2f quality=%d RT=%d universal=%d gradual=%d",
        config.enabled, config.snowfallLevel, config.snowDepth,
        static_cast<int>(config.quality), config.deformationResolution,
        config.universalCoverage, config.gradualRefill);
    Log(L"INFO", line);

    SnowSurface surface;
    SnowSurfaceSettings snowSettings{};
    snowSettings.initialDepth = config.snowDepth;
    snowSettings.refillPerSecond = config.refillRate;
    snowSettings.trackMaxDistance = config.trackMaxDistance;
    if (surface.Initialize(snowSettings)) {
        Log(L"INFO", L"Snow surface CPU grid initialized: 128x128, 0.5m cells.");
    } else {
        Log(L"ERROR", L"Snow surface CPU grid initialization failed.");
    }

    Log(L"INFO", L"WinterCore 0.3a CPU snow-data prototype initialized. Visible RenderWare effects are not connected yet.");
}
}
