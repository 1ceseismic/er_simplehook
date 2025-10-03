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
		g_GameData.pPlayerHP = mem.ResolveAddress("PlayerHP");
		g_GameData.pPlayerMaxHP = mem.ResolveAddress("PlayerMaxHP");


	}

	void ERGame::Update() {
		g_GameData.currentHP = mem.Read<uint32_t>(g_GameData.pPlayerHP);
		g_GameData.maxHP = mem.Read<uint32_t>(g_GameData.pPlayerMaxHP);
	}
}