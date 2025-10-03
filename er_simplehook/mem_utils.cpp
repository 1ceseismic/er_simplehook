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


// In mem_utils.cpp

uintptr_t MemManager::ResolveAddress(const std::string& name) {
	// 1. First, find the start of the chain. This must be a static base.
	std::string currentName = name;
	const PointerInfo* finalPointerInfo = nullptr;

	// This loop builds the full path from your target back to the static base.
	std::vector<const PointerInfo*> chain;
	while (m_pointers.count(currentName)) {
		const auto& info = m_pointers.at(currentName);
		chain.insert(chain.begin(), &info); // Prepend to reverse the order
		currentName = info.base;
	}

	// After the loop, currentName should hold the name of the static base (e.g., "WorldChrMan")
	if (!m_staticBases.count(currentName)) {
		std::cerr << "Pointer chain for '" << name << "' does not start from a known static base." << std::endl;
		return 0;
	}

	// 2. Get the initial address from the static RVA.
	uintptr_t rva = m_staticBases.at(currentName);
	uintptr_t currentAddress = Read<uintptr_t>(m_moduleBase + rva);

	if (currentAddress == 0) {
		std::cerr << "Static base '" << currentName << "' is a null pointer." << std::endl;
		return 0;
	}

	// 3. Walk the chain of pointers forward.
	for (const auto* info : chain) {
		// For each link in the chain, walk through its offsets.
		for (size_t i = 0; i < info->offsets.size(); ++i) {
			uintptr_t offset = info->offsets[i];

			// This is the key logic:
			// Is this the VERY LAST offset of the VERY LAST item in our chain?
			bool isFinalAddressCalculation = (info->name == name) && (i == info->offsets.size() - 1);

			if (isFinalAddressCalculation) {
				// If it's the final step, just add the offset to get the address of the value.
				currentAddress += offset;
			} else {
				// Otherwise, this is an intermediate pointer. Add the offset and read the address it points to.
				currentAddress = Read<uintptr_t>(currentAddress + offset);
			}

			// If any step in the chain results in a null pointer, the game state is likely not what we expect.
			if (currentAddress == 0) {
				std::cerr << "Pointer chain broke at '" << info->name << "' with offset 0x" << std::hex << offset << std::dec << std::endl;
				return 0;
			}
		}
	}

	return currentAddress;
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
