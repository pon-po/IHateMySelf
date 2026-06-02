#pragma once
#include "../../defines.h"
#include "../driver.h"
inline uintptr_t Il2cppGetHandle(int32_t ObjectHandleID) {
    uint64_t rdi_1 = (uint64_t)(ObjectHandleID >> 3);
    uint64_t rcx_1 = (uint64_t)((ObjectHandleID & 7) - 1);
    uintptr_t ObjectArray = driver.read<uintptr_t>((rcx_1 * 0x28) + global.gameAssembly + offsets::il2cpp::get_handle + 0x8) + (rdi_1 << 3);

    if (driver.read<uint8_t>((rcx_1 * 0x28) + global.gameAssembly + offsets::il2cpp::get_handle + 0x14) > 1)
        return driver.read<uintptr_t>(ObjectArray);

    uint32_t eax = driver.read<uint32_t>(ObjectArray);
    return static_cast<uintptr_t>(~eax);
}

namespace decrypts {
	inline uintptr_t base_networkable_0(uint64_t a1)
	{
		std::uintptr_t rax = driver.read<std::uintptr_t>(a1 + 0x18);
		std::uint32_t* rdx = (std::uint32_t*)&rax;
		std::uint32_t r8d = 0x2;
		std::uint32_t eax, ecx;
		do {
			ecx = *(std::uint32_t*)(rdx);
			eax = *(std::uint32_t*)(rdx);
			rdx = (std::uint32_t*)((std::uint8_t*)rdx + 0x4);
			ecx = ecx + 0x2FAF9B7B;
			eax = ecx;
			ecx = ecx << 0x9;
			eax = eax >> 0x17;
			ecx = ecx | eax;
			ecx = ecx - 0x307C0EA5;
			ecx = ecx ^ 0x50BB0B84;
			*((std::uint32_t*)rdx - 1) = ecx;
			--r8d;
		} while (r8d);
		return Il2cppGetHandle(rax);
	}

	inline uintptr_t base_networkable_1(uint64_t a1)
	{
		std::uintptr_t rax = driver.read<std::uintptr_t>(a1 + 0x18);
		std::uint32_t* rdx = (std::uint32_t*)&rax;
		std::uint32_t r8d = 0x2;
		std::uint32_t eax, ecx;
		do {
			ecx = *(std::uint32_t*)(rdx);
			eax = *(std::uint32_t*)(rdx);
			rdx = (std::uint32_t*)((std::uint8_t*)rdx + 0x4);
			ecx = ecx ^ 0x7FB09BA3;
			eax = ecx;
			ecx = ecx << 0x19;
			eax = eax >> 0x7;
			ecx = ecx | eax;
			ecx = ecx ^ 0x92589FA8;
			eax = ecx;
			ecx = ecx << 0x13;
			eax = eax >> 0xD;
			ecx = ecx | eax;
			*((std::uint32_t*)rdx - 1) = ecx;
			--r8d;
		} while (r8d);
		return Il2cppGetHandle(rax);
	}

	inline uint64_t cl_active_item(uint64_t encrypted) {
		uint32_t* chunks = reinterpret_cast<uint32_t*>(&encrypted);

		for (int i = 0; i < 2; i++) {
			uint32_t v = chunks[i];
			v ^= 0xD6590BF3;
			v += 0xD7F7ACDA;
			v = (v >> 0xd) | (v << 0x13);  // ROR 13
			v += 0xb442fa6f;
			chunks[i] = v;
		}

		return encrypted;
	}

	inline uint32_t encrypt_fov(float input) {
		uint32_t v = std::bit_cast<uint32_t>(input);
		v ^= 0x124C4872;
		v -= 0x5E713672;
		v = (v << 19) | (v >> 13);
		v -= 0x2A8335E5;
		return v;
	}
}