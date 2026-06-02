#pragma once
#include "../defines.h"
#include "../utils/offsets/decrypts.h"

struct PlayerData {
    uintptr_t address;
    uintptr_t visualState;
    uintptr_t boneTransforms[20];
    Vector3 position;
    Vector3 bonePositions[20];
    std::string name;
    bool isSleeping;
    bool isValid;
};

namespace Cache {
   inline std::vector<PlayerData> players;
   inline uintptr_t baseProjectile;
   inline std::mutex mtx;
   inline uintptr_t localPlayer;
   inline uintptr_t camera;
   inline bool initMenu = true;
   inline bool running = true;
}

namespace sdk {
    class BaseNetworkable {
    public:
        static uintptr_t get_baseNetworkable() {
            if (!global.gameAssembly) return 0;
            uintptr_t base = driver.read<uintptr_t>(global.gameAssembly + offsets::base_networkable::typeinfo);
            if (!base) return 0;
            uintptr_t fields = driver.read<uintptr_t>(base + offsets::base_networkable::static_fields);
            if (!fields) return 0;
            uintptr_t client_entity_encrypted = driver.read<uintptr_t>(fields + offsets::base_networkable::client_entities);
            if (!client_entity_encrypted) return 0;
            uintptr_t client_entity_decrypted = decrypts::base_networkable_0(client_entity_encrypted);
            if (!client_entity_decrypted) return 0;
            uintptr_t entity_list_encrypted = driver.read<uintptr_t>(client_entity_decrypted + offsets::base_networkable::entity_list);
            if (!entity_list_encrypted) return 0;
            uintptr_t entity_list_decrypted = decrypts::base_networkable_1(entity_list_encrypted);
            if (!entity_list_decrypted) return 0;
            uintptr_t res = driver.read<uintptr_t>(entity_list_decrypted + offsets::base_networkable::buffer);
            if (!res) return 0;
            return res;
        }
        static int get_size(uintptr_t baseNetworkable) {
            return driver.read<int>(baseNetworkable + offsets::base_networkable::entLS);
        }
        static uintptr_t get_entity(uintptr_t baseNetworkable, int i) {
            uintptr_t buffer = driver.read<uintptr_t>(baseNetworkable + offsets::base_networkable::buffer);
            if (!buffer) return 0;
            return driver.read<uintptr_t>(buffer + 0x20 + (i * 8));
        }
        static std::string GetClassNameXD(uintptr_t entity) {
            if (!entity) return "";
            uintptr_t pKlass = driver.read<uintptr_t>(entity);
            if (!pKlass) return "";
            uintptr_t pName = driver.read<uintptr_t>(pKlass + 0x10);
            if (!pName) return "";
            return driver.ReadString(pName);
        }
    };
    class MainCamera {
    public:
        static uintptr_t getCamera() {
            if (!global.gameAssembly) return 0;
            uintptr_t base = driver.ReadChain<uintptr_t>(global.gameAssembly, { offsets::main_camera::typeinfo, offsets::main_camera::static_fields });
            if (!base) return 0;
            uintptr_t object = driver.read<uintptr_t>(base + offsets::main_camera::instance);
            if (!object) return 0;
            uintptr_t res = driver.read<uintptr_t>(object + offsets::main_camera::buffer);
            return res;
        }
        static Matrix4x4 viewMatrix(uintptr_t camera) {
            return driver.read<Matrix4x4>(camera + static_cast<uintptr_t>(0x30C));
        }

    };
    class BasePlayer {
    public:
        uintptr_t address;
        BasePlayer(uintptr_t addr) : address(addr) {}

        uintptr_t GetVisualState() {
            if (!address) return 0;
            uintptr_t entityObject = driver.read<uintptr_t>(address + 0x10);
            if (!entityObject) return 0;
            uintptr_t gameObject = driver.read<uintptr_t>(entityObject + 0x30);
            if (!gameObject) return 0;
            uintptr_t entityClass = driver.read<uintptr_t>(gameObject + 0x30);
            if (!entityClass) return 0;
            uintptr_t entityTransform = driver.read<uintptr_t>(entityClass + 0x8);
            if (!entityTransform) return 0;
            return driver.read<uintptr_t>(entityTransform + 0x38);
        }

        uintptr_t GetBoneTransforms() {
            if (!address) return 0;
            uintptr_t model = driver.read<uintptr_t>(address + static_cast<uintptr_t>(offsets::BasePlayer::playerModel));
            if (!model) return 0;
            return driver.read<uintptr_t>(model + static_cast<uintptr_t>(0x50));
        }

        uintptr_t GetBoneTransform(uintptr_t boneTransforms, int id) {
            if (!boneTransforms) return 0;
            uintptr_t transform = driver.read<uintptr_t>(boneTransforms + 0x20 + (id * 8));
            if (!transform) return 0;
            return driver.read<uintptr_t>(transform + 0x38);
        }

        // Get head position - simple and reliable
        Vector3 GetHeadPosition() {
            if (!address) return { 0,0,0 };

            uintptr_t visualState = GetVisualState();
            if (!visualState) return { 0,0,0 };

            Vector3 pos = GetPosition(visualState);
            return Vector3(pos.x, pos.y + 1.6f, pos.z);
        }

        Vector3 GetPosition(uintptr_t visualState) {
            if (!visualState) return { 0,0,0 };
            return driver.read<Vector3>(visualState + 0x90);
        }
       static bool isPlayer(uintptr_t entity) {
            if (!entity || !driver.is_valid(entity)) return false;
            if (sdk::BaseNetworkable::GetClassNameXD(entity) == "BasePlayer")
            return true;
        }

       std::string GetName()
       {
           uint64_t pointer = driver.read<uint64_t>(address + offsets::BasePlayer::username);
           if (!pointer)
               return {};

           int length = driver.read<int>(pointer + 0x10);
           if (length <= 0)
               return {};

           std::wstring wide = driver.ReadWString(pointer + 0x14, length);
           if (wide.empty())
               return {};

           wide.erase(length);
           return { wide.begin(), wide.end() };
       }

        bool IsSleeping() {
            if (!address) return false;
            uint32_t flags = driver.read<uint32_t>(address + static_cast<uintptr_t>(offsets::BasePlayer::playerFlags));
            return (flags & enums::Sleeping);
        }

        bool IsWounded() {
            if (!address) return false;
            uint32_t flags = driver.read<uint32_t>(address + static_cast<uintptr_t>(offsets::BasePlayer::playerFlags));
            return (flags & enums::Wounded);
        }

        bool IsAlive() {
            if (!address) return false;
            // Check lifestate (0 = alive, 1 = dead)
            uint8_t lifestate = driver.read<uint8_t>(address + static_cast<uintptr_t>(0x268));
            return (lifestate == 0);
        }

        uint64_t GetTeam() {
            if (!address) return 0;
            return driver.read<uint64_t>(address + static_cast<uintptr_t>(offsets::BasePlayer::team));
        }

        // Get PlayerInput
        uintptr_t GetPlayerInput() {
            if (!address) return 0;
            return driver.read<uintptr_t>(address + offsets::BasePlayer::playerInput); // player_input offset 0x350
        }

        // Get/Set ViewAngles
        Vector3 GetViewAngles() {
            uintptr_t playerInput = GetPlayerInput();
            if (!playerInput) return { 0,0,0 };
            return driver.read<Vector3>(playerInput + static_cast<uintptr_t>(0x44));
        }
        // Get PlayerEyes
        uintptr_t GetPlayerEyes() {
            if (!address) return 0;
            return driver.read<uintptr_t>(address + 0x300); // player_eyes offset from new offsets
        }

        inline static void CacheLocalPlayer(uint64_t items) {
            uint64_t local = driver.read<uint64_t>(items + 0x20);
            if (local)
                Cache::localPlayer = local;
        }

    };
}