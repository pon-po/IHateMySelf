#pragma once
#include <iostream>

#define C_ENGINE(name, type, offset) inline constexpr type name = static_cast<type>(offset)

namespace offsets {
    namespace il2cpp {
        inline constexpr std::uintptr_t get_handle = 0xe8c3590;
    } //  il2cpp

    namespace base_networkable {
        inline constexpr std::uintptr_t typeinfo = 0xe525798;

        inline constexpr std::uint32_t static_fields = 0xb8;
        inline constexpr std::uint32_t client_entities = 0x18;
        inline constexpr std::uint32_t entity_list = 0x10;
        inline constexpr std::uint32_t buffer = 0x10;
        inline constexpr std::uint32_t entListBase = 0x10;
        inline constexpr std::uint32_t entLS = 0x18;
    } // base_networkable

    namespace main_camera {
        inline constexpr std::uintptr_t typeinfo = 0xe522fd0;

        inline constexpr std::uint32_t static_fields = 0xb8;
        inline constexpr std::uint32_t instance = 0xb0;
        inline constexpr std::uint32_t buffer = 0x10;
    } // main_camera

    namespace RecoilProperties {
        inline constexpr std::uintptr_t recoilYawMin = 0x18;
        inline constexpr std::uintptr_t recoilYawMax = 0x1c;
        inline constexpr std::uintptr_t recoilPitchMin = 0x20;
        inline constexpr std::uintptr_t recoilPitchMax = 0x24;
        inline constexpr std::uintptr_t newRecoilOverride = 0x80;
    } // RecoilProperties

    namespace BasePlayer {
        inline constexpr std::uintptr_t username = 0x330;
        inline constexpr std::uintptr_t team = 0x4e8;
        inline constexpr std::uintptr_t playerModel = 0x548;
        inline constexpr std::uintptr_t playerFlags = 0x660;
        inline constexpr std::uintptr_t playerInput = 0x448;
        inline constexpr std::uintptr_t clActiveItem = 0x518;
        inline constexpr std::uintptr_t playerInventory = 0x690;
    } // BasePlayer
    namespace PlayerModel {
        inline constexpr std::uintptr_t position = 0x210;
        inline constexpr std::uintptr_t velocity = 0x234;
        inline constexpr std::uintptr_t newVelocity = 0;
        inline constexpr std::uintptr_t SkinnedMultiMesh = 0x350;
    } // PlayerModel

    namespace BaseProjectile {
        inline constexpr std::uintptr_t recoilProp = 0x3b0;
        inline constexpr std::uintptr_t primaryMagazine = 0x388;


        C_ENGINE(ItemDefinition, uint64_t, 0xa0);
        C_ENGINE(reloadTime, uint64_t, 0x378);
        C_ENGINE(aimSway, uint64_t, 0x3A0);
        C_ENGINE(aimSwaySpeed, uint64_t, 0x3A4);
        C_ENGINE(internalBurstFireRateScale, uint64_t, 0x3E8);
        C_ENGINE(automatic, uint64_t, 0x338);
        C_ENGINE(noHeadshots, uint64_t, 0x2BE);
        C_ENGINE(deployDelay, uint64_t, 0x288);
        C_ENGINE(repeatDelay, uint64_t, 0x294);
        C_ENGINE(successFraction, uint64_t, 0x458);
        C_ENGINE(canChangeFireModes, uint64_t, 0x3d8);
        C_ENGINE(isBurstWeapon, uint64_t, 0x3D7);
        C_ENGINE(ammoType, uint64_t, 0x20);
        C_ENGINE(fractionalReload, uint64_t, 0x360);
        C_ENGINE(numShotsFired, uint64_t, 0x3CC);
        C_ENGINE(aimconeCurve, uint64_t, 0x3B0);
        C_ENGINE(aimCone, uint64_t, 0x3B8);
        C_ENGINE(hipAimCone, uint64_t, 0x3BC);
        C_ENGINE(aimconePenaltyPerShot, uint64_t, 0x3C0);
        C_ENGINE(aimConePenaltyMax, uint64_t, 0x3C4);
        C_ENGINE(stancePenaltyScale, uint64_t, 0x3D0);
        C_ENGINE(projectileVelocity, uint64_t, 0x40);
    } // BaseProjectile
    namespace ItemDefinition {
        inline constexpr std::uintptr_t shortName = 0x28;
        inline constexpr std::uintptr_t itemDisplayName = 0x40;
        inline constexpr std::uintptr_t itemModWearable = 0x158;
        C_ENGINE(category, uint64_t, 0x58);
        inline constexpr std::uintptr_t itemDisplayEnglish = 0x20;
    } // ItemDefinition

    namespace PlayerInventory {
        inline constexpr std::uintptr_t container1 = 0x38; // test these
        inline constexpr std::uintptr_t container2 = 0x58;
        inline constexpr std::uintptr_t container3 = 0x60;
    }

    namespace BaseViewModel {
        inline constexpr std::uintptr_t typeinfo = 0xe5205e0;
        inline constexpr std::uintptr_t animationEvents = 0xc8;
        inline constexpr std::uintptr_t list = 0x248;
    } // BaseViewModel
    namespace Item {
        inline constexpr std::uintptr_t itemDefinition = 0xc0;
        inline constexpr std::uintptr_t itemUid = 0x38;
        inline constexpr std::uintptr_t itemUid2 = 0x98;
        inline constexpr std::uintptr_t itemUid3 = 0xc8;
        inline constexpr std::uintptr_t itemUid4 = 0xd0; // test these
        inline constexpr std::uintptr_t heldEntity = 0x40; // test these
        inline constexpr std::uintptr_t heldEntity2 = 0x80;
        inline constexpr std::uintptr_t health = 0;
        inline constexpr std::uintptr_t maxHealth = 0;
    } // Item
}