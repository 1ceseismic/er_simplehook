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

uintptr_t MemManager::ResolvePointerChain(const std::string& name, std::set<std::string>& visited) {
	if (m_addrCache.count(name)) {
		return m_addrCache.at(name);
	}

	if (visited.count(name)) {
		std::cerr << "Error: Circular dependencys detected involving: " << name << std::endl;
		return 0;
	}
	visited.insert(name);

	uintptr_t baseAddress = 0;

	if (m_staticBases.count(name)) {
		baseAddress = m_moduleBase + m_staticBases.at(name);
	} else if (m_pointers.count(name)) {
		const auto& info = m_pointers.at(name);

		uintptr_t parentAddress = ResolvePointerChain(info.base, visited);
		if (parentAddress == 0) return 0;

		// Now, follow the pointer chain from the resolved parent address
		auto& mem = MemManager::Get();
		uintptr_t currentAddress = parentAddress;

		for (size_t i = 0; i < info.offsets.size() - 1; ++i) {
			currentAddress = mem.Read<uintptr_t>(currentAddress + info.offsets[i]);
			if (currentAddress == 0) return 0;
		}
		baseAddress = currentAddress + info.offsets.back();

	} else {
		std::cerr << "Error: Address name not found in definitions: " << name << std::endl;
		return 0;
	}

	m_addrCache[name] = baseAddress; //cache res
	return baseAddress;
}

uintptr_t MemManager::ResolveAddress(const std::string& name) {
	std::set<std::string> visited;
	return ResolvePointerChain(name, visited);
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
