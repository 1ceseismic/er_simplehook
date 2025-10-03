#include "ERGame.hpp"
#include "GameData.hpp"
#include "json.hpp"
#include "logger.h"
#include "mem_utils.hpp"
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

		auto& mem = MemManager::Get();
		uintptr_t base = mem.GetModuleBaseAddress();

		if (!mem.Load("addresses.json")) {
			std::cerr << "failed to load adresses.json\n";
			return;
		}

		g_GameData.pPlayerHP = mem.ResolveAddress("PlayerHP");
		g_GameData.pPlayerMaxHP = mem.ResolveAddress("PlayerMaxHP");
		g_GameData.pPlayerSP = mem.ResolveAddress("PlayerSP");
		g_GameData.pPlayerMaxSP = mem.ResolveAddress("PlayerMaxSP");
		g_GameData.pCoordinates = mem.ResolveAddress("xPlayer");
		g_GameData.pAnimation = mem.ResolveAddress("PlayerAnimation");

		std::cout << "gamedata pplayerhp in ergame init: " << g_GameData.pPlayerHP << "\n";
		//LOG_INFO("resolved addresses");
		//LOG_FILE("test log file");

		//g_GameData.pWorldChrMan = mem.Read<uintptr_t>(base + Offsets::WorldChrMan_RVA);
		//g_GameData.pWorldChrMan = mem.Read<uintptr_t>(base + Offsets::GameDataMan_RVA);

		//if (g_GameData.pPlayerHP) {
		//	std::cout << "PlayerHP address found: 0x" << std::hex << g_GameData.pPlayerHP << std::endl;
		//} else {
		//	std::cout << "Warning: Could not resolve PlayerHP address." << std::endl;
		//}

	}

	void ERGame::Update() {
		if (!g_GameData.pWorldChrMan) return;

		auto& mem = MemManager::Get();

		int currentHp = mem.Read<int>(g_GameData.pPlayerHP);
		int maxHp = mem.Read<int>(g_GameData.pPlayerMaxHP);
		int animation = mem.Read<int>(g_GameData.pAnimation);


		//if (g_GameData.pCoordinates) {
		//	float x = mem.Read<float>(g_GameData.pCoordinates + 0); // xPlayer offset is 0 from its own address
		//	float z = mem.Read<float>(g_GameData.pCoordinates + 4); // zPlayer is at +4
		//	float y = mem.Read<float>(g_GameData.pCoordinates + 8); // yPlayer is at +8
		//	g_GameData.pPlayerPosition->x = x;
		//	g_GameData.pPlayerPosition->y = y;
		//	g_GameData.pPlayerPosition->z = z;

		//}

		//g_GameData.pLocalPlayer = mem.Read<uintptr_t>(g_GameData.pWorldChrMan + 0x1E508);
		//if (!g_GameData.pLocalPlayer) return;

		//uintptr_t pPlayerIns = mem.Read<uintptr_t>(g_GameData.pLocalPlayer + 0x190);
		//if (!pPlayerIns) return;

		//g_GameData.pPlayerStats = (PlayerStats*)(pPlayerIns + 0x0);
		//g_GameData.pPlayerPosition = (Vector3*)(pPlayerIns + 0x68 + 0x70);
	}
}