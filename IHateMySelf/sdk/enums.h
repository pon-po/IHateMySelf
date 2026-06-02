#pragma once
#include <iostream>
namespace enums {
	inline int boneIds[] = {
		48, 47, 46, 43, 1,
		2, 3, 4,
		13, 14, 15,
		24, 25, 26,
		55, 56, 57
	};

	enum PlayerFlags : int {
		Unused1 = 1,
		Unused2 = 2,
		IsAdmin = 4,
		ReceivingSnapshot = 8,
		Sleeping = 16,
		Spectating = 32,
		Wounded = 64,
		IsDeveloper = 128,
		Connected = 256,
		VoiceMuted = 512,
		ThirdPersonViewmode = 1024,
		EyesViewmode = 2048,
		ChatMute = 4096,
		NoSprint = 8192,
		Aiming = 16384,
		DisplaySash = 32768,
		Relaxed = 65536,
		SafeZone = 131072,
		ServerFall = 262144,
		Incapacitated = 524288,
		Workbench1 = 1048576,
		Workbench2 = 2097152,
		Workbench3 = 4194304,
		ModifyClan = 8388608,
		BuffCold = 16777216,
		BuffHot = 33554432,
		BuffTea = 67108864,
		LoadingAfterTransfer = 134217728
	};
}