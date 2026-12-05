#pragma once
#include "imgui.h"

namespace Theme {
    struct Accent { ImU32 col; const char* name; const char* banner; };
    inline ImU32 Accent_ = IM_COL32(162, 162, 162, 255);
    inline int   AccentIdx = 0;
    inline bool  MenuLeft = true;

    inline ImU32 A(float a) {
        return (Accent_ & 0x00FFFFFF) | ((ImU32)(a * 255) << 24);
    }
    inline void Set(int idx) {
        static const ImU32 c[] = {
            IM_COL32(162,162,162,255), IM_COL32(79,187,187,255),
            IM_COL32(167,0,0,255),     IM_COL32(43,59,85,255),
            IM_COL32(248,229,101,255)
        };
        AccentIdx = idx; Accent_ = c[idx];
    }
    inline const char* BannerURL() {
        static const char* u[] = {
            "https://aryamenu.lol/vjmi/grey.png", "https://aryamenu.lol/vjmi/blue.png",
            "https://aryamenu.lol/vjmi/red.png",  "https://aryamenu.lol/vjmi/cyborg.png",
            "https://aryamenu.lol/vjmi/minon.png"
        };
        return u[AccentIdx];
    }
    inline void Style() {
        ImGuiStyle& s = ImGui::GetStyle();
        s.WindowRounding = 0; s.FrameRounding = 2; s.ScrollbarRounding = 0;
        s.WindowPadding = ImVec2(0, 0); s.ItemSpacing = ImVec2(0, 2);
        s.Colors[ImGuiCol_WindowBg] = ImVec4(0, 0, 0, 0.80f);
        s.Colors[ImGuiCol_ChildBg] = ImVec4(0, 0, 0, 0.80f);
        s.Colors[ImGuiCol_Border] = ImVec4(0.67f, 0.67f, 0.67f, 0.16f);
        s.Colors[ImGuiCol_Text] = ImVec4(1, 1, 1, 1);
        s.Colors[ImGuiCol_TextDisabled] = ImVec4(1, 1, 1, 0.45f);
        s.Colors[ImGuiCol_Separator] = ImVec4(0.67f, 0.67f, 0.67f, 0.16f);
        s.Colors[ImGuiCol_Header] = ImVec4(1, 1, 1, 0.06f);
        s.Colors[ImGuiCol_HeaderHovered] = ImVec4(1, 1, 1, 0.10f);
        s.Colors[ImGuiCol_FrameBg] = ImVec4(0, 0, 0, 0.55f);
    }
}