#pragma once

#include "json.hpp"
#include <cmath>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>
#include <windows.h>

extern void Nop(BYTE* dst, unsigned int size);
extern void Patch(BYTE* dst, BYTE* src, unsigned int size);
extern void toggleBit(uintptr_t addr, int bitIndex);
extern void SetBit(uintptr_t address, int bitIndex, bool enable);
extern bool ReadBit(uintptr_t address, int bitIndex);

struct PointerInfo {
	std::string name; // e.g. 'PlayerHP'
	std::string base;
	std::vector<uint32_t> offsets;
	std::string type;
};


template<typename T> inline
T Read(uintptr_t address) {
	__try {
		return *(T*)(address);
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		return T{};
	}
}

template<typename T> inline
void Write(uintptr_t address, T value) {
	__try {
		*(T*)(address) = value;
		return;
	} __except (EXCEPTION_EXECUTE_HANDLER) {
	}
}


class MemManager {
public:

	static MemManager& Get() {
		static MemManager instance;
		return instance;
	}

	void Attach(HMODULE module) {
		m_moduleBase = reinterpret_cast<uintptr_t>(module);
		std::cout << "Base attached: 0x" << std::hex << m_moduleBase << "\n";
	}


	uintptr_t ResolveStaticBase(const std::string& sb);
	uintptr_t ResolveAddress(const std::string& name);
	uintptr_t pToAddr(uintptr_t base, const std::vector<uint32_t>& offsets);

	void CacheClear() { m_addrCache.clear(); }
	bool Load(const std::string& filename);

	uintptr_t GetModuleBaseAddress() {
		return m_moduleBase;
	}

private:
	MemManager() = default;
	~MemManager() { if (m_processHandle) CloseHandle(m_processHandle); }

	static MemManager instance;
	HMODULE m_processHandle = NULL;
	uintptr_t m_moduleBase = 0;

	std::map<std::string, uintptr_t> m_addrCache;
	std::map<std::string, uintptr_t> m_staticBases;
	std::map<std::string, PointerInfo> m_pointers;

}; //MemManager
