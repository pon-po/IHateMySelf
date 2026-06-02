#define IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_ENABLE_WIN32_DEFAULT_IME_FUNCTIONS
#include "visual.h"

void esp::espFunction() {
    if (!Config::Visual::ESP::enabled) return;
    if (global.viewMatrix.m[0][0] == 0.0f) return;

    std::vector<PlayerData> localPlayers;
    {
        std::lock_guard<std::mutex> lock(Cache::mtx);
        localPlayers = Cache::players;
    }
    if (localPlayers.empty()) return;

     ESP::Render(localPlayers);
    
}