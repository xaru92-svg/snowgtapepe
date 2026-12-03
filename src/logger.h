#pragma once
#include <string>
namespace wc { void InitLogger(const std::wstring& path); void Log(const wchar_t* level, const wchar_t* message); }
