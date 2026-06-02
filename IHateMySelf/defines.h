#pragma once
#include <Windows.h>

#include <iostream>
#include <string>
#include <vector>
#include <bit>
#include <thread>
#include <mutex>
#include <chrono>

#include <d3d11.h>
#include <dwmapi.h>
#include <TlHelp32.h>

#include "utils/math/Vector.h"
#include "utils/offsets/offsets.h"
#include "utils/overlay/menu/config/config.h"
#include "sdk/enums.h"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dwmapi.lib")

#define LOG(text, ...) printf(text "\n", ##__VA_ARGS__)

struct globals {
	uintptr_t gameAssembly;
	Matrix4x4 viewMatrix;
	int screenWidth;
	int screenHeight;
};

inline globals global;