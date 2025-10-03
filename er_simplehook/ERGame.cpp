#include "ERGame.hpp"
#include "GameData.hpp"
#include "mem_utils.hpp"


namespace Offsets
{
	uintptr_t WorldChrMan_RVA = 0x3D65F88;
	uintptr_t GameDataMan_RVA = 0x3D5DF38;
	// rest from yaml/json
}


namespace ER
{
	void ERGame::Init() {
		auto& mem = MemManager::Get();
		uintptr_t base = mem.GetModuleBaseAddress();

		g_GameData.pWorldChrMan = mem.Read<uintptr_t>(base + Offsets::WorldChrMan_RVA);
		g_GameData.pWorldChrMan = mem.Read<uintptr_t>(base + Offsets::GameDataMan_RVA);
	}

	void ERGame::Update() {
		if (!g_GameData.pWorldChrMan) return;

		auto& mem = MemManager::Get();


		g_GameData.pLocalPlayer = mem.Read<uintptr_t>(g_GameData.pWorldChrMan + 0x1E508);
		if (!g_GameData.pLocalPlayer) return;

		uintptr_t pPlayerIns = mem.Read<uintptr_t>(g_GameData.pLocalPlayer + 0x190);
		if (!pPlayerIns) return;

		g_GameData.pPlayerStats = (PlayerStats*)(pPlayerIns + 0x0);
		g_GameData.pPlayerPosition = (Vector3*)(pPlayerIns + 0x68 + 0x70);
	}
}