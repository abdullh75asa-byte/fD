// overlay.h
#pragma once
#include <windows.h>
namespace Overlay {
    bool Init();
    void Render();
    void Shutdown();
    HWND  Window();
    extern WNDPROC OrigWndProc;
    LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
}