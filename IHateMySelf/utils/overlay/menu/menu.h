#pragma once
#define  IMGUI_DEFINE_MATH_OPERATORS
#include "../../../imgui/imgui.h"
#include "../../../imgui/imgui_internal.h"
#include "../../../imgui/backends/imgui_impl_dx11.h"
#include "../../../imgui/backends/imgui_impl_win32.h"
#include <d3d9.h>
#include <tchar.h>
#include <bit>
#include <thread>
#include <mutex>

#include "bytes.hpp"
#include "customs/custom.h"

#include "../../overlay/overlay.h"
#include "../../../sdk/base.h"

#define ALPHA    ( ImGuiColorEditFlags_AlphaPreview | ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_AlphaBar | ImGuiColorEditFlags_InputRGB | ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_PickerHueBar | ImGuiColorEditFlags_NoBorder )
#define NO_ALPHA ( ImGuiColorEditFlags_NoTooltip    | ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_NoAlpha | ImGuiColorEditFlags_InputRGB | ImGuiColorEditFlags_Float | ImGuiColorEditFlags_NoDragDrop | ImGuiColorEditFlags_PickerHueBar | ImGuiColorEditFlags_NoBorder )

using namespace ImGui;
static ID3D11Device* g_pd3dDevice = nullptr;
static ID3D11DeviceContext* g_pd3dDeviceContext = nullptr;
static IDXGISwapChain* g_pSwapChain = nullptr;
static ID3D11RenderTargetView* g_mainRenderTargetView = nullptr;

void CleanupDeviceD3D();


bool setupMenu(HWND hWnd) {
    DXGI_SWAP_CHAIN_DESC sd;
    ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 0;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    UINT createDeviceFlags = 0;
    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };

    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, createDeviceFlags,
        featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain,
        &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext
    );

    if (hr != S_OK) return false;

    ID3D11Texture2D* pBackBuffer = nullptr;
    g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    if (pBackBuffer) {
        g_pd3dDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_mainRenderTargetView);
        pBackBuffer->Release();
    }
    else return false;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.IniFilename = NULL;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

    ImGui::StyleColorsDark();

    ImGui_ImplWin32_Init(hWnd);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

    ImFontConfig font_config;
    font_config.PixelSnapH = false;
    font_config.FontDataOwnedByAtlas = false;
    font_config.OversampleH = 5;
    font_config.OversampleV = 5;
    font_config.RasterizerMultiply = 1.2f;

    static const ImWchar ranges[] = {
        0x0020, 0x00FF, // Basic Latin + Latin Supplement
        0x0400, 0x052F, // Cyrillic + Cyrillic Supplement
        0x2DE0, 0x2DFF, // Cyrillic Extended-A
        0xA640, 0xA69F, // Cyrillic Extended-B
        0xE000, 0xE226, // icons
        0,
    };

    font_config.GlyphRanges = ranges;

    io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\tahoma.ttf", 14, &font_config, ranges);
    io.Fonts->AddFontFromMemoryTTF(icons_binary, sizeof icons_binary, 15, &font_config, ranges);

    return true;
}


// Main code
int drawMenu() {

    static bool bools[50]{};
    static int ints[50]{};
    vector < const char* > items = { "Head", "Chest", "Body", "Legs", "Feet" };

    static float color[4] = { 1.f, 1.f, 1.f, 1.f };

    PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(510, 380));

    {
        RECT rect;
        GetClientRect(Overlay::hwnd, &rect);
        global.screenWidth = rect.right - rect.left;
        global.screenHeight = rect.bottom - rect.top;
    }

    ImGui::Begin("Hello, world!", NULL, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse); {

        auto window = GetCurrentWindow();
        auto draw = window->DrawList;
        auto pos = window->Pos;
        auto size = window->Size;
        auto style = GetStyle();

        custom.m_anim = ImLerp(custom.m_anim, 1.f, 0.03f);

        draw->AddLine(pos + ImVec2(65, 40), pos + ImVec2(size.x - 15, 40), ImColor(1.f, 1.f, 1.f, 0.05f));

        switch (custom.m_tab) {

        case 0:

            SetCursorPos(ImVec2(70, 13));
            BeginGroup();

            for (int i = 0; i < custom.rage_subtabs.size(); ++i) {

                if (custom.sub_tab(custom.rage_subtabs.at(i), custom.m_rage_subtab == i) && custom.m_rage_subtab != i)
                    custom.m_rage_subtab = i, custom.m_anim = 0.f;

                if (i != custom.rage_subtabs.size() - 1)
                    SameLine();
            }

            EndGroup();

            SetCursorPos(ImVec2(65, 50));
            BeginChild("##aim", ImVec2(GetWindowWidth() - 80, GetWindowHeight() - 80)); {

                switch (custom.m_rage_subtab) {

                case 0:

                    custom.begin_child("General", ImVec2(GetWindowWidth() / 2 - GetStyle().ItemSpacing.x / 2, GetWindowHeight())); {

                        Checkbox("Enable", &bools[0]); SameLine(GetWindowWidth() - 33); ColorEdit4("##color", color, ALPHA);
                        SliderInt("Field of View", &ints[0], 0, 100);
                        Combo("Hitbox", &ints[1], items.data(), items.size());
                        Button("Button", ImVec2(GetWindowWidth() - 20, 20));

                    } custom.end_child();

                    SameLine();

                    custom.begin_child("Other", ImVec2(GetWindowWidth() / 2 - GetStyle().ItemSpacing.x / 2, GetWindowHeight())); {

                        for (int i = 1; i < 2; ++i)
                            Checkbox(std::to_string(i).c_str(), &bools[i]);

                    } custom.end_child();

                    break;

                }

            } EndChild();

            break;

        case 1:

            SetCursorPos(ImVec2(70, 13));
            BeginGroup();

            for (int i = 0; i < custom.visuals_subtabs.size(); ++i) {

                if (custom.sub_tab(custom.visuals_subtabs.at(i), custom.m_visuals_subtab == i) && custom.m_visuals_subtab != i)
                    custom.m_visuals_subtab = i, custom.m_anim = 0.f;

                if (i != custom.visuals_subtabs.size() - 1)
                    SameLine();
            }

            EndGroup();

            SetCursorPos(ImVec2(65, 50));
            BeginChild("##visuals_childs", ImVec2(GetWindowWidth() - 80, GetWindowHeight() - 80)); {

                switch (custom.m_visuals_subtab) {

                case 0:

                    custom.begin_child("ESP", ImVec2(GetWindowWidth() / 2 - GetStyle().ItemSpacing.x / 2, GetWindowHeight())); {
                        Checkbox("Enable", &Config::Visual::ESP::enabled);
                        Checkbox("Render name", &Config::Visual::ESP::name);
                        ColorEdit4("Color online", Config::Visual::ESP::color_online);
                        Checkbox("Render sleepers", &Config::Visual::ESP::sleep);

                        if (Config::Visual::ESP::sleep)
                            ColorEdit4("Color sleepers", Config::Visual::ESP::color_sleep);

                        Checkbox("Render HP", &Config::Visual::ESP::hp);

                    } custom.end_child();

                    SameLine();

                    custom.begin_child("Colored models", ImVec2(GetWindowWidth() / 2 - GetStyle().ItemSpacing.x / 2, GetWindowHeight())); {

                    } custom.end_child();

                    break;

                }

            } EndChild();

            break;

        }

        SetCursorPosY(0);
        custom.tab_area("##tab_area", ImVec2(50, size.y - 20), []() {

            for (int i = 0; i < custom.tabs.size(); ++i)
                if (custom.tab(custom.tabs_icons.at(i), custom.tabs.at(i), custom.m_tab == i) && custom.m_tab != i)
                    custom.m_tab = i, custom.m_anim = 0.f;

            });

        // footer
        draw->AddRectFilled(pos + ImVec2(0, size.y - 20), pos + size, ImColor(15, 14, 21), style.WindowRounding, ImDrawFlags_RoundCornersBottom);
        draw->AddText(pos + ImVec2(5, size.y - 18), GetColorU32(ImGuiCol_Text), "I hate myself");
        draw->AddText(pos + ImVec2(size.x - CalcTextSize("Nakson_Play").x - 5, size.y - 18), GetColorU32(ImGuiCol_Text), "Nakson_Play");

    } ImGui::End();

    PopStyleVar(2);
}
ID3D11Device* getD3DDevice() { return g_pd3dDevice; }
ID3D11DeviceContext* getD3DDeviceContext() { return g_pd3dDeviceContext; }
IDXGISwapChain* getSwapChain() { return g_pSwapChain; }
ID3D11RenderTargetView* getRenderTargetView() { return g_mainRenderTargetView; }

void CleanupDeviceD3D() {
    if (g_mainRenderTargetView) { g_mainRenderTargetView->Release(); g_mainRenderTargetView = nullptr; }
    if (g_pSwapChain) { g_pSwapChain->Release(); g_pSwapChain = nullptr; }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); g_pd3dDeviceContext = nullptr; }
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = nullptr; }
}