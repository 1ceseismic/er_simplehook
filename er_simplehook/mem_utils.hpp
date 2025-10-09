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

struct PointerInfo {
	std::string name; // e.g. 'PlayerHP'
	std::string base;
	std::vector<uint32_t> offsets;
	std::string type;
	int bitIndex = -1;
	uintptr_t addr = 0;
};

extern void Nop(BYTE* dst, unsigned int size);
extern void Patch(BYTE* dst, BYTE* src, unsigned int size);
extern void toggleBit(uintptr_t* addr, int bitIndex);
extern void SetBit(uintptr_t* address, int bitIndex, bool enable);
extern bool ReadBit(uintptr_t* address, int bitIndex);
extern void toggleFlag(uintptr_t* flagptr);
extern void toggleValue(uintptr_t* entry);
extern bool ReadValue(uintptr_t* ptr);
extern void WriteValue(PointerInfo& entry, bool value);

template <typename T>
inline T Read(uintptr_t address) {
	__try {
		return *(T*)(address);
	} __except (EXCEPTION_EXECUTE_HANDLER) {

	}
}

template <typename T>
inline void Write(uintptr_t address, T value) {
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


	uintptr_t ResolveStaticBase(const std::string& sb, uintptr_t* asPtr);
	uintptr_t ResolveAddress(const std::string& name, uintptr_t* asPtr);
	uintptr_t pToAddr(uintptr_t base, const std::vector<uint32_t>& offsets);
	PointerInfo& GetPtrInfo(uintptr_t* ptraddr);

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
	std::unordered_map<uintptr_t*, PointerInfo*> m_ptrToInfo;

}; //MemManager
