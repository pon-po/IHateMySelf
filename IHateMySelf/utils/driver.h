#pragma once
#include "../defines.h"

class Driver {
	DWORD		pid = 0;
	HANDLE		hProcess = nullptr;
public:
	bool inject(LPCWSTR processName);
	bool Read(uintptr_t address, void* buffer, size_t size) const {
		SIZE_T bytes = 0;
		BOOL ok = ReadProcessMemory(hProcess, reinterpret_cast<LPCVOID>(address), buffer, size, &bytes);
		return ok && bytes == size;
	}

	bool Write(uintptr_t address, const void* buffer, size_t size) const {
		SIZE_T bytes = 0;
		BOOL ok = WriteProcessMemory(hProcess, reinterpret_cast<LPVOID>(address), buffer, size, &bytes);
		return ok && bytes == size;
	}

	template<typename T>
	T read(uintptr_t address) {
		T val{};
		Read(address, &val, sizeof(T));
		return val;
	}

	template<typename T>
	bool write(uintptr_t address, const T& val) {
		return Write(address, &val, sizeof(T));
	}
	template<typename T>
	T ReadChain(uint64_t address, const std::vector<uint64_t>& offsets) {
		uint64_t cur = address;
		for (size_t i = 0; i < offsets.size() - 1; i++)
		{
			cur = read<uint64_t>(cur + offsets[i]);
			if (!is_valid(cur)) return T{};
		}
		return read<T>(cur + offsets.back());
	}

	std::string ReadString(uint64_t address) {
		char buf[128]{};
		if (!Read(address, buf, sizeof(buf))) return "";
		buf[127] = '\0';
		return std::string(buf);
	}

	std::wstring ReadWString(uint64_t address, size_t size) {
		if (!size || size > 2048) return L"";
		std::vector<wchar_t> buf(size);
		if (!Read(address, buf.data(), size * sizeof(wchar_t))) return L"";
		return std::wstring(buf.data());
	}
	static bool is_valid(uint64_t address) {
		return address > 0x10000 && address < 0x7FFFFFFFFFFF && address != 0xCCCCCCCCCCCCCCCC;
	}
};

inline Driver driver;

static bool is_valid(uint64_t address)
{
	return address > 0x10000 && address < 0x7FFFFFFFFFFF && address != 0xCCCCCCCCCCCCCCCC;
}
