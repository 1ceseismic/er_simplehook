#pragma once
#include "utils.hpp"
#include <memory>
#include <string>
#include <vector>
#include <windows.h>

extern void Nop(BYTE* dst, unsigned int size);
extern void Patch(BYTE* dst, BYTE* src, unsigned int size);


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

	uintptr_t ResolvePointerChain(uintptr_t baseAddr, const std::vector <uintptr_t>& offsets);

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
}; //namspace MemManager
