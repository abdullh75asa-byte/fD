cmake_minimum_required(VERSION 3.21)
project(AryaMenu CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui/imgui.cpp")
    message(FATAL_ERROR "third_party/imgui ناقص — شغّل fetch.bat الأول")
endif()

set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui")
add_library(imgui STATIC
    "${IMGUI_DIR}/imgui.cpp" "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp" "${IMGUI_DIR}/imgui_widgets.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_win32.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_dx11.cpp")
target_include_directories(imgui PUBLIC "${IMGUI_DIR}" "${IMGUI_DIR}/backends")
target_link_libraries(imgui PUBLIC d3d11 dxgi dwmapi)

set(MH_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/minhook")
file(GLOB MH_SRC "${MH_DIR}/src/*.c" "${MH_DIR}/src/hde/*.c")
add_library(minhook STATIC ${MH_SRC})
target_include_directories(minhook PUBLIC "${MH_DIR}/include")
target_compile_definitions(minhook PRIVATE _CRT_SECURE_NO_WARNINGS)

add_library(arya SHARED
    src/dllmain.cpp src/overlay.cpp src/hooks.cpp src/lua.cpp
    src/features.cpp src/menu.cpp src/data.cpp src/tex.cpp)

target_include_directories(arya PRIVATE src)
target_link_libraries(arya PRIVATE imgui minhook
    d3d11 dxgi dxguid d3dcompiler dwmapi ole32 windowscodecs winhttp shlwapi)

if (MSVC)
    target_compile_options(arya PRIVATE /utf-8 /permissive- /MP /EHsc)
    target_link_options(arya PRIVATE /IGNORE:4099)
    set_target_properties(arya PROPERTIES PREFIX "" SUFFIX ".dll")
endif()

add_executable(aryainject injector/main.cpp)
if (MSVC)
    target_compile_options(aryainject PRIVATE /utf-8)
endif()