#include "logger.h"
#include <windows.h>
#include <cstdio>
#include <mutex>

namespace wc {
static FILE* g_file = nullptr;
static std::mutex g_lock;
void InitLogger(const std::wstring& path) {
    std::lock_guard<std::mutex> guard(g_lock);
    if (g_file) return;
    _wfopen_s(&g_file, path.c_str(), L"a+, ccs=UTF-8");
    if (g_file) { fwprintf(g_file, L"\n[WinterCore] logger initialized\n"); fflush(g_file); }
}
void Log(const wchar_t* level, const wchar_t* message) {
    std::lock_guard<std::mutex> guard(g_lock);
    if (!g_file) return;
    SYSTEMTIME t{}; GetLocalTime(&t);
    fwprintf(g_file, L"[%02u:%02u:%02u.%03u][%ls] %ls\n", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds, level, message);
    fflush(g_file);
}
}
