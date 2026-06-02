// У меня начались каникулы, по этому я решил написать свой экстернал чит на раст :D (29.06.26);

#include "defines.h"
#include "utils/overlay/overlay.h"
#include "utils/driver.h"
#include "sdk/base.h"
#include "utils/overlay/menu/menu.h"
#include "features/visual.h"
#include "features/world.h"


void camera_thread() {
    while (Cache::running) {
        {
            std::lock_guard<std::mutex> lock(Cache::mtx);
            Cache::camera = sdk::MainCamera::getCamera();
            global.viewMatrix = sdk::MainCamera::viewMatrix(Cache::camera);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(2));

    }
}

void update_thread() {
    while (Cache::running) {
        static auto pidr = std::chrono::steady_clock::now();
        if (std::chrono::steady_clock::now() - pidr > std::chrono::seconds(1)) {
            uintptr_t base = sdk::BaseNetworkable::get_baseNetworkable();
            if (!base || !driver.is_valid(base)) continue;
            int count = sdk::BaseNetworkable::get_size(base);
            if (count < 0 || count > 50000) continue;

            uintptr_t list = driver.read<uintptr_t>(base + offsets::base_networkable::entListBase);
            sdk::BasePlayer::CacheLocalPlayer(list);

            std::vector<PlayerData> tempPlayers;
            for (int i = 0; i < count; i++) {
                uintptr_t entity = sdk::BaseNetworkable::get_entity(base, i);
                if (!entity || !driver.is_valid(entity)) continue;

                if (sdk::BaseNetworkable::GetClassNameXD(entity) != "BasePlayer")
                    continue;

                sdk::BasePlayer bp(entity);
                PlayerData data;
                data.address = entity;
                data.visualState = bp.GetVisualState();
                data.name = bp.GetName();
                data.isSleeping = bp.IsSleeping();
                data.isValid = true;
                tempPlayers.push_back(data);
            }
            std::lock_guard<std::mutex> lock(Cache::mtx);
            Cache::players = std::move(tempPlayers);
            pidr = std::chrono::steady_clock::now();
        }
        {
            std::lock_guard<std::mutex> lock(Cache::mtx);
            for (auto& p : Cache::players) {
                if (!driver.is_valid(p.address)) continue;
                sdk::BasePlayer bp(p.address);
                p.position = bp.GetPosition(p.visualState);

            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
}

void focus(HWND hwnd, bool menuOpen) {
    long style = GetWindowLongW(hwnd, GWL_EXSTYLE);
    if (menuOpen) {
        style &= ~WS_EX_TRANSPARENT;
        SetWindowLongW(hwnd, GWL_EXSTYLE, style);
        SetForegroundWindow(hwnd);
        SetActiveWindow(hwnd);
    }
    else {
        style |= WS_EX_TRANSPARENT;
        SetWindowLongW(hwnd, GWL_EXSTYLE, style);
    }
}

int main() {
    bool entered = false;
    while (!driver.inject(L"RustClient.exe")) {
        if (!entered) {
            std::cout << "Start rust pls!\n";
            entered = true;
        }
        Sleep(2000);
    }

    if (!Overlay::Init()) {
        MessageBoxA(0, "failed to create the overlay", "pidor", MB_OKCANCEL);
        return 0;
    }

    if (!setupMenu(Overlay::hwnd)) {
        MessageBoxA(0, "failed to init directx 11", "error", MB_OK);
        return 1;
    }

    HWND gameHwnd = FindWindowA("UnityWndClass", "Rust");
    if (gameHwnd) Overlay::UpdatePosition(gameHwnd);

    std::thread(camera_thread).detach();
    std::thread(update_thread).detach();

    MSG msg;
    ZeroMemory(&msg, sizeof(msg));

    ID3D11Device* d3dDevice = getD3DDevice();
    ID3D11DeviceContext* d3dContext = getD3DDeviceContext();
    IDXGISwapChain* swapChain = getSwapChain();
    ID3D11RenderTargetView* rtView = getRenderTargetView();

    while (msg.message != WM_QUIT) {

            gameHwnd = FindWindowA("UnityWndClass", "Rust");
            if (gameHwnd) Overlay::UpdatePosition(gameHwnd);
            else break;

        Overlay::PollMessages();

        if (GetAsyncKeyState(VK_INSERT) & 1) {
            Cache::initMenu = !Cache::initMenu;
            focus(Overlay::hwnd, Cache::initMenu);
        }
        if (GetAsyncKeyState(VK_END) & 1) break;

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        if (Cache::initMenu) {
            drawMenu();
        }
        // register modules

        ESP::RenderWatermark();
        esp::espFunction();
        WeaponSetting::applyRecoil(0.0f);


        // end
        ImGui::EndFrame();
        ImGui::Render();

        const float color[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        d3dContext->OMSetRenderTargets(1, &rtView, nullptr);
        d3dContext->ClearRenderTargetView(rtView, color);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        swapChain->Present(0, 0);
    }

    Cache::running = false;
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();
    ::DestroyWindow(Overlay::hwnd);

    return 0;
}