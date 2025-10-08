#include "json.hpp"
#include "mem_utils.hpp"
#include <fstream>
#include <iostream>
#include <string>

extern "C" IMAGE_DOS_HEADER __ImageBase;
//uintptr_t MemManager::ResolvePointerChain(uintptr_t baseOffset, const std::vector<uintptr_t>& offsets) {
//	uintptr_t addr = m_moduleBase + baseOffset;
//
//	for (auto offset : offsets) {
//		addr = *reinterpret_cast<uintptr_t*>(addr);
//		if (!addr) return 0;
//		addr += offset;
//	}
//
//	return addr;
//}

using json = nlohmann::json;


uintptr_t MemManager::ResolveStaticBase(const std::string& sb_name) {
	return Read<uintptr_t>(m_moduleBase + m_staticBases.at(sb_name));
}

uintptr_t MemManager::ResolveAddress(const std::string& name) {
	if (!m_pointers.count(name)) {
		std::cerr << "Definition for '" << name << "' not found in addresses config." << std::endl;
		return 0;
	}

	const auto& final_pointer_info = m_pointers.at(name);

	// Build the full chain of base names until we hit a static base
	std::vector<std::string> base_chain;
	std::string current_base = final_pointer_info.base;
	while (m_pointers.count(current_base)) {
		base_chain.insert(base_chain.begin(), current_base);
		current_base = m_pointers.at(current_base).base;
	}

	//current_base should be a static base e.g WorldChrMan
	if (!m_staticBases.count(current_base)) {
		std::cerr << "Pointer chain for '" << name << "' does not start from a known static base." << std::endl;
		return 0;
	}

	// Start traversal from the static base RVA
	uintptr_t current_address = Read<uintptr_t>(m_moduleBase + m_staticBases.at(current_base));
	if (current_address == 0) return 0;

	// Walk the intermediate chains (e.g., LocalPlayer, PlayerStatsComponent)
	for (const auto& base_name : base_chain) {
		const auto& info = m_pointers.at(base_name);
		for (const auto& offset : info.offsets) {
			current_address = Read<uintptr_t>(current_address + offset);
			if (current_address == 0) return 0;
		}
	}

	for (size_t i = 0; i < final_pointer_info.offsets.size(); ++i) {
		uintptr_t offset = final_pointer_info.offsets[i];

		// last offset; we just add it to get the final address
		if (i == final_pointer_info.offsets.size() - 1) {
			current_address += offset;
		} else {
			//othrwise, dereference it
			current_address = Read<uintptr_t>(current_address + offset);
		}

		if (current_address == 0) return 0;
	}

	return current_address;
}

uintptr_t MemManager::pToAddr(uintptr_t base, const std::vector<uint32_t>& offsets) {
	uintptr_t addr = base;
	for (size_t i = 0; i < offsets.size(); ++i) {
		addr = Read<uintptr_t>(addr + offsets[i]);  // safe read wrapper
		if (!addr) break;
	}
	return addr;
}


void ParsePointerSection(const json& section, std::map<std::string, PointerInfo>& map) {
	for (auto& [key, value] : section.items()) {
		PointerInfo info;
		info.name = key;
		info.base = value.at("base").get<std::string>();
		info.type = value.at("type").get<std::string>();
		for (const auto& offset : value.at("offsets")) {
			info.offsets.push_back(offset.get<intptr_t>());
		}
		map[key] = info;
	}
}


bool MemManager::Load(const std::string& filename) {
	char path[MAX_PATH];
	GetModuleFileNameA((HINSTANCE)&__ImageBase, path, MAX_PATH);  //ImageBase is this dll

	auto full = std::filesystem::path(path).parent_path() / filename;
	std::ifstream file(full);
	std::cout << "loaded address config from: " << full << "\n";

	try {
		json data = json::parse(file);

		for (auto& [key, value] : data.at("bases_static").items()) {
			m_staticBases[key] = value.get<uintptr_t>();
		}

		ParsePointerSection(data.at("pointers"), m_pointers);
		ParsePointerSection(data.at("teleport"), m_pointers);

	} catch (const std::exception& e) {
		std::cerr << "Error parsing " << filename << e.what() << std::endl;
		return false;
	}

	return true;
}


/// <summary>
/// Clear Bytes
/// </summary>
/// <param name="dst">Address</param>
/// <param name="size">Size</param>
void Nop(BYTE* dst, unsigned int size) {
	DWORD oldprotect;
	VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldprotect);
	memset(dst, 0x90, size);
	VirtualProtect(dst, size, oldprotect, &oldprotect);
}

/// <summary>
/// Patch Bytes
/// </summary>
/// <param name="dst">Address</param>
/// <param name="src">Value</param>
/// <param name="size">Size</param>
void Patch(BYTE* dst, BYTE* src, unsigned int size) {
	DWORD oldprotect;
	VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldprotect);
	memcpy(dst, src, size);
	VirtualProtect(dst, size, oldprotect, &oldprotect);
}

/// <summary>
/// togglea specific bit within a byte
/// bitindex values: 0-7  i.e index within byte
/// </summary>
/// <param name="addr"></param>
/// <param name="bitIndex"></param>
void toggleBit(uintptr_t addr, int bitIndex) {
	__try {
		uint8_t value = *(uint8_t*)addr;
		value ^= (1 << bitIndex); //xor toggle
		*(uint8_t*)addr = value;
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		return;
	}
}

void SetBit(uintptr_t address, int bitIndex, bool enable) {
	__try {
		uint8_t value = *(uint8_t*)address;
		if (enable)
			value |= (1 << bitIndex);   // set bit
		else
			value &= ~(1 << bitIndex);  // clear bit
		*(uint8_t*)address = value;
	} __except (EXCEPTION_EXECUTE_HANDLER) {}
}

bool ReadBit(uintptr_t address, int bitIndex) {
	__try {
		uint8_t value = *(uint8_t*)address;
		return (value & (1 << bitIndex)) != 0;
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

