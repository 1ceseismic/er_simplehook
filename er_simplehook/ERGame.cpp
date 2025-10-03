#include "ERGame.hpp"
#include "GameData.hpp"
#include "json.hpp"
#include "logger.h"
#include "mem_utils.hpp"
#include <cstdint>
#include <iostream>

namespace Offsets
{
	uintptr_t WorldChrMan_RVA = 0x3D65F88;
	uintptr_t GameDataMan_RVA = 0x3D5DF38;
	// rest from yaml/json
}


namespace ER
{
	void ERGame::Init() {
		std::cout << "initialisng ERGAME\n";

		mem = MemManager::Get();
		uint64_t base = mem.GetModuleBaseAddress();
		std::cout << "ergame init module base: " << base << "\n";

		if (!mem.Load("addresses.json")) {
			std::cerr << "failed to load adresses.json\n";
			return;
		}

	}

	void ERGame::Update() {
		uintptr_t base = mem.GetModuleBaseAddress();
		if (base == 0) return;

		uintptr_t addrOf_pWorldChrMan = base + 0x3D65F88;
		uintptr_t pWorldChrMan = mem.Read<uintptr_t>(addrOf_pWorldChrMan);
		std::cout << "1. WorldChrMan\n" << "  Addr of Ptr: 0x" << std::hex << addrOf_pWorldChrMan << "\n"
			<< "  Ptr Value  : 0x" << std::hex << pWorldChrMan << std::endl;
		if (pWorldChrMan == 0) return;

		uintptr_t addrOf_pLocalPlayer = pWorldChrMan + 0x1E508;
		uintptr_t pLocalPlayer = mem.Read<uintptr_t>(addrOf_pLocalPlayer);
		std::cout << "2. LocalPlayer\n"
			<< "  Addr of Ptr: 0x" << std::hex << addrOf_pLocalPlayer << "\n"
			<< "  Ptr Value: 0x" << std::hex << pLocalPlayer << std::endl;
		if (pLocalPlayer == 0) return;

		uintptr_t addrOf_tempPtr = pLocalPlayer + 0x190;
		uintptr_t tempPtr = mem.Read<uintptr_t>(addrOf_tempPtr);
		std::cout << "3. PlayerStatsComponent (Part 1)\n" << "  Addr of Ptr: 0x" << std::hex << addrOf_tempPtr << "\n"
			<< "  Ptr Value  : 0x" << std::hex << tempPtr << std::endl;
		if (tempPtr == 0) return;

		uintptr_t addrOf_pStatsComponent = tempPtr + 0x0;
		uintptr_t pPlayerStatsComponent = mem.Read<uintptr_t>(addrOf_pStatsComponent);
		std::cout << "3. PlayerStatsComponent (Part 2)\n"
			<< "   Addr of Ptr: 0x" << std::hex << addrOf_pStatsComponent << "\n"
			<< "  Ptr Value  : 0x" << std::hex << pPlayerStatsComponent << std::endl;
		if (pPlayerStatsComponent == 0) return;

		// --- Step 4: PlayerHP (Final value) ---
		uintptr_t addrOfHP = pPlayerStatsComponent + 0x138;
		g_GameData.currentHP = mem.Read<uint32_t>(addrOfHP); // Reading a 4-byte int
		std::cout << "4. PlayerHP\n" << "   - Final Addr : 0x" << std::hex << addrOfHP << std::endl;

		std::cout << "========================================" << std::endl;
		std::cout << "success, cur HP: " << std::dec << g_GameData.currentHP << std::endl;

	}
}