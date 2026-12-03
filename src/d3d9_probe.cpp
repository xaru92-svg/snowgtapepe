
#include "d3d9_probe.h"
#include "logger.h"
#include <windows.h>

namespace wc {

void ProbeD3D9Runtime() {
    HMODULE d3d9 = GetModuleHandleW(L"d3d9.dll");

    if (!d3d9) {
        Log(L"WARN", L"D3D9 runtime module d3d9.dll is not loaded yet.");
        return;
    }

    Log(L"INFO", L"D3D9 runtime module detected.");

    FARPROC create9 = GetProcAddress(d3d9, "Direct3DCreate9");

    if (!create9) {
        Log(L"ERROR", L"Direct3DCreate9 export is missing.");
        return;
    }

    Log(L"INFO", L"Direct3DCreate9 export is available.");
    Log(L"INFO", L"D3D9 probe only: GTA game device has not been acquired or hooked.");
}

}
