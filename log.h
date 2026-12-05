#pragma once
#include <windows.h>
#include <cstdio>
inline void AryaLog(const char* fmt, ...) {
    char buf[2048]; va_list a; va_start(a, fmt);
    vsnprintf(buf, sizeof buf, fmt, a); va_end(a);
    OutputDebugStringA(buf); OutputDebugStringA("\n");
    FILE* f = nullptr;
    if (fopen_s(&f, "arya.log", "a") == 0 && f) { fprintf(f, "%s\n", buf); fclose(f); }
}