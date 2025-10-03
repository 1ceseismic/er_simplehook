#pragma once

#include "json.hpp"
#include "utils.hpp"
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>
#include <windows.h>

extern void Nop(BYTE* dst, unsigned int size);
extern void Patch(BYTE* dst, BYTE* src, unsigned int size);

struct PointerInfo {
	std::string name; // e.g. "PlayerHP"
	std::string base;
	std::vector<intptr_t> offsets;
	std::string type;
};

class MemManager {
public:

	static MemManager& Get() {
		static MemManager instance;
		return instance;
	}

	void Attach(HANDLE phandle) {
		m_processHandle = phandle;
	}

	//static bool Initialise();
	//uintptr_t ResolvePointerChain(uintptr_t baseAddr, const std::vector <uintptr_t>& offsets);
	uintptr_t ResolveAddress(const std::string& name);
	uintptr_t ResolvePointerChain(const std::string& name, std::set<std::string>& visited);

	void CacheClear() { m_addrCache.clear(); }


	bool Load(const std::string& filename);

	template<typename T>
	T Read(uintptr_t address) {
		T value{};
		if (m_processHandle) {
			ReadProcessMemory(m_processHandle, (LPCVOID)address, &value, sizeof(T), nullptr);
		}
		return value;
	}

	template<typename T>
	bool Write(uintptr_t address, T value) {
		if (m_processHandle) {
			return WriteProcessMemory(m_processHandle, (LPVOID)address, &value, sizeof(T), nullptr);
		}
		return false;
	}

	uintptr_t GetModuleBaseAddress() { return m_moduleBase; }
private:
	MemManager() = default;
	~MemManager() { if (m_processHandle) CloseHandle(m_processHandle); }

	static MemManager instance;
	HANDLE m_processHandle = NULL;
	uintptr_t m_moduleBase = 0;

	std::map<std::string, uintptr_t> m_addrCache;
	std::map<std::string, uintptr_t> m_staticBases;
	std::map<std::string, PointerInfo> m_pointers;

}; //MemManager
