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
extern void toggleBit(uintptr_t addr, int bitIndex);
extern void SetBit(uintptr_t address, int bitIndex, bool enable);
extern bool ReadBit(uintptr_t address, int bitIndex);
extern void toggleFlag(uintptr_t flagptr);
extern void toggleValue(uintptr_t* entry);
extern bool ReadValue(uintptr_t* ptr);
extern void WriteValue(PointerInfo& entry, uint64_t value);

template <typename T>
inline T Read(uintptr_t address) {
	__try {
		return *(T*)(address);
	} __except (EXCEPTION_EXECUTE_HANDLER) {

	}
}


inline void ReadBytes(uintptr_t fromAddr, BYTE* ToBuffer, size_t size) {
	for (unsigned int i = 0; i < size; ++i) {
		ToBuffer[i] = Read<BYTE>(fromAddr + i);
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

	void Attach(HMODULE module, size_t moduleSize) {
		m_moduleHandle = module;
		m_moduleBase = reinterpret_cast<uintptr_t>(module);
		m_moduleSize = moduleSize;
	}


	uintptr_t ResolveStaticBase(const std::string& sb, uintptr_t* asPtr);
	uintptr_t ResolveAddress(const std::string& name, uintptr_t* asPtr);
	uintptr_t pToAddr(uintptr_t base, const std::vector<uint32_t>& offsets);
	PointerInfo* GetPtrInfo(uintptr_t* ptraddr);
	uintptr_t FindSignature(uintptr_t startAddress, size_t scanSize, const std::vector<std::string>& signature);

	void CacheClear() { m_addrCache.clear(); }
	bool Load(const std::string& filename);

	uintptr_t GetModuleBaseAddress() {
		return m_moduleBase;
	}

	size_t getModuleSize() {
		return m_moduleSize;
	}

private:
	MemManager() = default;
	~MemManager() { if (m_moduleHandle) CloseHandle(m_moduleHandle); }

	static MemManager instance;
	HMODULE m_moduleHandle = NULL;
	uintptr_t m_moduleBase = 0;
	size_t m_moduleSize = 0;
	std::map<std::string, uintptr_t> m_addrCache;
	std::map<std::string, uintptr_t> m_staticBases;
	std::map<std::string, PointerInfo> m_pointers;
	std::unordered_map<uintptr_t*, PointerInfo*> m_ptrToInfo;

}; //MemManager



struct MemoryPatch {
private:
	uintptr_t m_address = 0;
	std::vector<BYTE> m_originalBytes;
	std::vector<BYTE> m_patchedBytes;
	bool m_bIsPatched = false;

public:
	bool isEnabled() { return m_bIsPatched; }

	/// <summary>
	/// Prepares the patch by reading the original bytes from memory.
	/// </summary>
	/// <param name="address">The memory address to be patched.</param>
	/// <param name="patchBytes">The new bytes to write for the patch</param>
	/// <returns>True if initialization was successful</returns>
	bool Initialize(uintptr_t address, const std::vector<BYTE>& patchBytes) {
		if (!address || m_bIsPatched) return false; //dont re-init while still patched
		m_address = address;
		m_patchedBytes = patchBytes;
		m_originalBytes.resize(patchBytes.size());

		for (size_t i = 0; i < m_originalBytes.size(); ++i) {
			m_originalBytes[i] = Read<BYTE>(m_address + i);
		}
		if (m_originalBytes == patchBytes) {
			std::cout << "patch initialised, BUT patchbytes and originalbytes already match - likely already initialised" << std::endl;
		} else {
			std::cout << "patch initialised with address: " << address << std::endl;
		}

		return true;
	}

	/// <summary>
	/// Toggles the patch on or off based on the provided boolean state.
	/// </summary>
	/// <param name="enable">True to enable the patch, false to disable.</param>
	void Toggle(bool enable) {
		if (!m_address) return;

		std::cout << "patch toggled to: " << enable << std::endl;
		if (enable && !m_bIsPatched) {
			Patch((BYTE*)m_address, m_patchedBytes.data(), (unsigned int)m_patchedBytes.size());
			m_bIsPatched = true;
		} else if (!enable && m_bIsPatched) {
			Patch((BYTE*)m_address, m_originalBytes.data(), (unsigned int)m_originalBytes.size());
			m_bIsPatched = false;
		}
	}

	template<typename T>
	void UpdatePatchBytes(T val) {
		if (m_address == 0) {
			std::cerr << "patch address is null; can't update\n";
			return;
		}
		if (sizeof(T) > m_patchedBytes.size()) {
			std::cerr << "patch update error: value size " << sizeof(T)
				<< " bytes is larger than the patch buffer " << m_patchedBytes.size() << " bytes" << std::endl;
			return;
		}

		Toggle(false);
		memcpy(m_patchedBytes.data(), &val, m_patchedBytes.size());
		Toggle(true);
		std::cout << "patch val updated to: " << val << std::endl;
	}


	/// Gets the value that this patch is configured to write.
	template<typename T>
	T GetPatchedValue() {
		if (m_patchedBytes.empty() || sizeof(T) > m_patchedBytes.size()) {
			std::cerr << "Error: Cannot get patched value, patch is not initialized or size mismatch." << std::endl;
			return T{};
		}
		T value;
		memcpy(&value, m_patchedBytes.data(), sizeof(T));
		return value;
	}

	/// Reads the current value directly from game memory at the patch address
	template<typename T>
	T GetCurrentValue() {
		if (m_address == 0) {
			std::cerr << "Error: Cannot get current value, patch address is null." << std::endl;
			return T{};
		}
		return Read<T>(m_address);
	}

};