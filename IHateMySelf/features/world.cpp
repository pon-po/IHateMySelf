#include "world.h"

uint64_t WeaponSetting::getHeldEntity()
{
    uint64_t baseViewModel = driver.read<uintptr_t>(global.gameAssembly + offsets::BaseViewModel::typeinfo);
    if (!baseViewModel)
        return 0;

    uint64_t staticFields = driver.read<uintptr_t>(baseViewModel + 0xB8);
    uint64_t viewModelList = driver.read<uintptr_t>(staticFields + offsets::BaseViewModel::list);
    if (!viewModelList)
        return 0;

    uint64_t chain1 = driver.read<uintptr_t>(viewModelList + 0x10);
    uint64_t chain2 = driver.read<uintptr_t>(chain1 + 0x20);
    uint64_t animationEvents = driver.read<uintptr_t>(chain2 + offsets::BaseViewModel::animationEvents);

    uint64_t heldEntity = driver.read<uintptr_t>(animationEvents + 0x28);

    return heldEntity;
}

bool WeaponSetting::applyRecoil(float scale) {
    if (!Config::World::GunSettings::NoRecoil) return false;

        uintptr_t localAddr = Cache::localPlayer;

        if (!localAddr || !driver.is_valid(localAddr))
            return false;
        

        uintptr_t heldEntity = getHeldEntity();
        if (!heldEntity || !driver.is_valid(heldEntity)) 
            return false;
        
        uintptr_t recoil_prop = driver.read<uintptr_t>(heldEntity + offsets::BaseProjectile::recoilProp);
        if (!recoil_prop) return false; 

        uintptr_t recoilOverride = driver.read<uintptr_t>(recoil_prop + offsets::RecoilProperties::newRecoilOverride);
        if (!recoilOverride) return false; 

        driver.write<float>(recoilOverride + offsets::RecoilProperties::recoilPitchMax, scale);
        driver.write<float>(recoilOverride + offsets::RecoilProperties::recoilPitchMin, scale);
        driver.write<float>(recoilOverride + offsets::RecoilProperties::recoilYawMax, scale);
        driver.write<float>(recoilOverride + offsets::RecoilProperties::recoilYawMin, scale);
    
    return true;
}

bool WeaponSetting::restoreRecoil() {
	return applyRecoil(0.0F);
}