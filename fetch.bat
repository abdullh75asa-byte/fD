@echo off
setlocal
where git >nul 2>nul || (echo [X] git not installed & pause & exit /b 1)
if not exist third_party mkdir third_party

if not exist third_party\imgui (
    git clone --depth 1 --branch v1.91.5 https://github.com/ocornut/imgui third_party\imgui
) else echo [=] imgui already present

if not exist third_party\minhook (
    git clone --depth 1 --branch v1.3.4 https://github.com/TsudaKageyu/minhook third_party\minhook
) else echo [=] minhook already present

if not exist third_party\imgui\backends\imgui_impl_dx11.cpp (
    echo [X] imgui clone failed & pause & exit /b 1
)
echo [OK] dependencies ready
pause