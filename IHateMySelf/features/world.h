#pragma once
#include "../defines.h"
#include "../sdk/base.h"

class WeaponSetting {
public:	
	static uintptr_t getHeldEntity();
    static bool applyRecoil(float scale);
	static bool restoreRecoil();
};