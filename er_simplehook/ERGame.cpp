#include "ERGame.hpp"
#include "GameData.hpp"
#include "json.hpp"
#include "logger.h"
#include "mem_utils.hpp"
#include <cstdint>
#include <iostream>


namespace ER
{
	void ERGame::Init() {
		std::cout << "initialisng ERGAME\n";

		mem = MemManager::Get();
		uintptr_t base = mem.GetModuleBaseAddress();
		std::cout << "ergame init module base: " << base << "\n";

		if (!mem.Load("addresses.json")) {
			std::cerr << "failed to load adresses.json\n";
			return;
		}
		//simple sanity test
		g_GameData.pPlayerHP = mem.ResolveAddress("PlayerHP");
		g_GameData.pPlayerMaxHP = mem.ResolveAddress("PlayerMaxHP");

		uintptr_t wcm_base = mem.ResolveStaticBase("WorldChrMan");
		std::cout << "value at wcm_base = " << wcm_base << "\n";
		auto wcm_BasePtr = Read<uint64_t>(wcm_base) + 0x1F1B0;

		uintptr_t p_world_chr_man = mem.ResolveStaticBase("WorldChrMan");
		uintptr_t p_local_player = mem.ResolveAddress("LocalPlayer");
		std::cout << "WorldChrMan is at: 0x" << std::hex << p_world_chr_man << std::endl;
		std::cout << "LocalPlayer is at: 0x" << std::hex << p_local_player << std::endl;

		uintptr_t p_stats_component = mem.ResolveAddress("PlayerStatsComponent");
		if (p_stats_component == 0) {
			std::cerr << "FAILED to resolve PlayerStatsComponent pointer\n";
			return;
		}
		g_GameData.pCharData = (pChrData*)p_stats_component;
		std::cout << "Successfully found PlayerStatsComponent at address: 0x"
			<< std::hex << (uintptr_t)g_GameData.pCharData << std::dec << std::endl;
	}

	void ERGame::Update() {
		g_GameData.currentHP = Read<uint32_t>(g_GameData.pPlayerHP);
		g_GameData.maxHP = Read<uint32_t>(g_GameData.pPlayerMaxHP);



	}
}