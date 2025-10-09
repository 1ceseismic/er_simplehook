#include "ERGame.hpp"
#include "json.hpp"
#include "mem_utils.hpp"
#include <fstream>
#include <iostream>
#include <string>

extern "C" IMAGE_DOS_HEADER __ImageBase;
using json = nlohmann::json;

PointerInfo& MemManager::GetPtrInfo(uintptr_t* ptraddr) {
	if (ptraddr == nullptr || !ptraddr || ptraddr == NULL) {
		std::cout << "ptraddr given to getptrinfo  was NULLPTR\n";
	} else {
		std::cout << "dereffed ptraddr passed to getptrinfo: " << *ptraddr << "\n";
	}
	auto it = m_ptrToInfo.find(ptraddr);
	if (it == m_ptrToInfo.end()) std::cout << "ptr passed to getptrinfo not in map\n";
	return *it->second;
}

uintptr_t MemManager::ResolveStaticBase(const std::string& sb_name, uintptr_t* asPtr) {
	uintptr_t resolvedAddress = Read<uintptr_t>(m_moduleBase + m_staticBases.at(sb_name));
	if (asPtr != nullptr) { *asPtr = resolvedAddress; }
	return resolvedAddress;
}

uintptr_t MemManager::ResolveAddress(const std::string& name, uintptr_t* asPtr) {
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
	base_chain.insert(base_chain.begin(), current_base);

	// 1. Check if the chain is empty or if its FIRST element is not a static base.
	if (base_chain.empty() || !m_staticBases.count(base_chain.front())) {
		std::cerr << "Pointer chain for '" << name << "' does not start from a known static base." << std::endl;
		return 0;
	}

	// 2. Get the static base name from the front of the chain.
	const std::string static_base_name = base_chain.front();
	// Remove it from the chain since we're about to process it.
	base_chain.erase(base_chain.begin());

	// 3. Start traversal from the static base address.
	uintptr_t current_address = Read<uintptr_t>(m_moduleBase + m_staticBases.at(static_base_name));
	if (current_address == 0) return 0;

	// 4. Walk the rest of the intermediate chains (e.g., LocalPlayer, PlayerStatsComponent).
	//    The static base is already handled, so we just loop through what's left.
	for (const auto& base_name : base_chain) {
		const auto& info = m_pointers.at(base_name);
		for (const auto& offset : info.offsets) {
			current_address = Read<uintptr_t>(current_address + offset);
			if (current_address == 0) return 0;
		}
	}

	current_address = pToAddr(current_address, final_pointer_info.offsets);
	if (current_address == 0) return 0;

	m_pointers.at(name).addr = current_address;
	PointerInfo& info = m_pointers.at(name);

	if (asPtr != nullptr) {
		*asPtr = current_address;
		m_ptrToInfo[asPtr] = &info;
	}

	return current_address;
}

uintptr_t MemManager::pToAddr(uintptr_t base, const std::vector<uint32_t>& offsets) {
	uintptr_t addr = base;
	for (size_t i = 0; i < offsets.size() - 1; ++i) {
		addr = Read<uintptr_t>(addr + offsets[i]);  // safe read wrapper
		if (!addr) break;
	}
	addr += offsets.back();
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
		info.bitIndex = value.contains("bit") ? value.at("bit").get<int>() : -1;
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

bool ReadValue(uintptr_t* ptr) {
	PointerInfo& entry = mem.GetPtrInfo(ptr);

	if (entry.addr == 0) std::cout << "ptr in readvalue has null .addr (0) \n";
	uintptr_t* addr = &entry.addr;

	if (entry.type == "bit" && entry.bitIndex >= 0) {
		return ReadBit(addr, entry.bitIndex);
	} else if (entry.type == "byte") {
		return Read<uint8_t>(*addr);
	} else if (entry.type == "int") {
		return Read<uint32_t>(*addr);
	} else if (entry.type == "float") {
		return Read<float_t>(*addr);
	}
	return false;
}

void WriteValue(PointerInfo& entry, bool value) {
	std::cout << "entry name writevalue: " << entry.name << "\n";
	std::cout << "entry addr: " << std::hex << entry.addr << "\n";
	std::cout << "entry bitIndex: " << std::hex << entry.bitIndex << "\n";

	if (entry.type == "bit" && entry.bitIndex >= 0) {
		SetBit(&entry.addr, entry.bitIndex, value);
	} else if (entry.type == "byte") {
		Write<uint8_t>(entry.addr, value ? 1 : 0);
	} else if (entry.type == "int") {
		Write<uint32_t>(entry.addr, value);
	} else if (entry.type == "float") {
		Write<float_t>(entry.addr, value);
	} else {
		std::cout << "type passed to writeValue doesnt exist\n";
	}
}


void Nop(BYTE* dst, unsigned int size) {
	DWORD oldprotect;
	VirtualProtect(dst, size, PAGE_EXECUTE_READWRITE, &oldprotect);
	memset(dst, 0x90, size);
	VirtualProtect(dst, size, oldprotect, &oldprotect);
}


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
void toggleBit(uintptr_t* addr, int bitIndex) {
	std::cout << "togling at addr: " << addr << " bit index: " << bitIndex << "\n";
	__try {
		uint8_t value = *(uint8_t*)*addr;
		value ^= (1 << bitIndex); //xor toggle
		*(uint8_t*)*addr = value;
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		return;
	}
}

void SetBit(uintptr_t* address, int bitIndex, bool enable) {
	std::cout << "setting bit at 0x" << *address << " bitindex: " << bitIndex << '\n';
	__try {
		uint8_t value = *(uint8_t*)*address;
		if (enable)
			value |= (1 << bitIndex);   // set bit
		else
			value &= ~(1 << bitIndex);  // clear bit
		*(uint8_t*)*address = value;
	} __except (EXCEPTION_EXECUTE_HANDLER) {}
}

bool ReadBit(uintptr_t* address, int bitIndex) {
	__try {
		uint8_t value = *(uint8_t*)*address;
		return (value & (1 << bitIndex)) != 0;
	} __except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

/// <summary>
/// im lazy so this is for uintptr_t type
/// </summary>
/// <param name="flagptr"></param>
void toggleFlag(uintptr_t* flagptr) {
	if (!flagptr) {
		std::cout << "flag passed to toggleFlag is null, returning \n";
		return;
	}

	std::cout << "toggleflag passed flagptr: " << flagptr << "\n";
	bool newFlagState = Read<bool>(*flagptr) == 0 ? 1 : 0;
	std::cout << "new flag val: " << newFlagState << "\n";
	Write(*flagptr, newFlagState);
	std::cout << "read flag post-write: " << Read<bool>(*flagptr) << "\n";

}

/// <summary>
/// for PointerInfo objects; handles both bits & non-bits
/// </summary>
/// <param name="entry">PointerInfo ref</param>
void toggleValue(uintptr_t* entry_ptr) {
	if (entry_ptr == nullptr) {
		std::cout << "pinfo passed to toggleval is null, returning" << "\n";
		return;
	}
	std::cout << "ptr passed to togglevalue: " << *entry_ptr << "\n";

	PointerInfo& entry = MemManager::Get().GetPtrInfo(entry_ptr);
	uintptr_t* addr = &entry.addr;

	if (addr == 0) {
		std::cout << "pinfo passed to toggleval is null, returning" << "\n";
		return;
	}

	if (entry.type == "bit" && entry.bitIndex >= 0) {
		std::cout << "toggleval bit name: " << entry.name << "\n";
		toggleBit(addr, entry.bitIndex);
	} else {
		std::cout << "write val \n";
		Write(*addr, Read<bool>(*addr) == 0 ? 1 : 0);
	}

}

