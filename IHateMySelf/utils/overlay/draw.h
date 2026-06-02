#pragma once
#define IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_ENABLE_WIN32_DEFAULT_IME_FUNCTIONS
#include "../math/other.h"
#include "../../defines.h"
#include "../../imgui/imgui.h"
#include "../../sdk/base.h"
#include "../../imgui/backends/imgui_impl_dx9.h"
#include "../../imgui/backends/imgui_impl_win32.h"

namespace ESP {
    inline void DrawLine(Vector3 start, Vector3 end, ImU32 color) {
        Vector2 s, e;
        if (w2s(start, s, global.screenWidth, global.screenHeight) &&
            w2s(end, e, global.screenWidth, global.screenHeight)) {
            ImGui::GetForegroundDrawList()->AddLine(ImVec2(s.x, s.y), ImVec2(e.x, e.y), color, 1.2f);
        }
    }

    inline void DrawBox(ImDrawList* ground, Vector3 position, float height, ImU32 color) {
        Vector2 top, bottom;
        Vector3 topWorld = { position.x, position.y + height, position.z };

        if (w2s(position, bottom, global.screenWidth, global.screenHeight) &&
            w2s(topWorld, top, global.screenWidth, global.screenHeight)) {

            float h = bottom.y - top.y;
            float w = h / 2.0f;

            ImGui::GetForegroundDrawList()->AddRect(
                ImVec2(top.x - (w / 2), top.y),
                ImVec2(top.x + (w / 2), bottom.y),
                color,
                0.0f, 0, 1.2f
            );
        }
    }
    inline void RenderWatermark() {
        char watermark[64];
        sprintf_s(watermark, "I hate my self");

        ImGui::GetForegroundDrawList()->AddRectFilled(ImVec2(10, 10), ImVec2(100, 25), IM_COL32(150, 150, 150, 120), 3);
        ImGui::GetForegroundDrawList()->AddText(ImVec2(15, 10), IM_COL32(255, 255, 255, 255), watermark);
    }

    inline void Render(const std::vector<PlayerData>& players) {
        if (!Config::Visual::ESP::enabled) return;
        ImDrawList* background = ImGui::GetBackgroundDrawList();
        ImDrawList* foreground = ImGui::GetForegroundDrawList();
        for (const auto& player : players) {
            Vector2 top, bottom;
            Vector3 topWorld = { player.position.x, player.position.y + 1.8f, player.position.z };

            if (player.address == Cache::localPlayer) continue;
            if (!player.isValid) continue;
            if (player.position.x == 0.0f && player.position.z == 0.0f) continue;

            ImU32 col = player.isSleeping ? ImGui::ColorConvertFloat4ToU32(*(ImVec4*)Config::Visual::ESP::color_sleep) : ImGui::ColorConvertFloat4ToU32(*(ImVec4*)Config::Visual::ESP::color_online);

            DrawBox(background, player.position, 1.8f, col);

            Vector2 screenPos;
            if (w2s(player.position, screenPos, global.screenWidth, global.screenHeight)) {

                if (Config::Visual::ESP::name)
                foreground->AddText(ImVec2(screenPos.x, screenPos.y - 15.0f), col, player.name.c_str());
                if (Config::Visual::ESP::sleep && player.isSleeping)
                foreground->AddText(ImVec2(screenPos.x + 20, screenPos.y - 25.0f), col, "[sleeper]");
            }
        }
    }
}