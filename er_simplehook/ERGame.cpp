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
		uint64_t base = mem.GetModuleBaseAddress();
		std::cout << "ergame init module base: " << base << "\n";

		if (!mem.Load("addresses.json")) {
			std::cerr << "failed to load adresses.json\n";
			return;
		}
		g_GameData.pPlayerHP = mem.ResolveAddress("PlayerHP");
		g_GameData.pPlayerMaxHP = mem.ResolveAddress("PlayerMaxHP");

		//g_GameData.pXGlobal = mem.ResolveAddress("xGlobal");
		//g_GameData.pYGlobal = mem.ResolveAddress("yGlobal");
		//g_GameData.pZGlobal = mem.ResolveAddress("zGlobal");

		g_GameData.playerPTR = (mem.Read<uintptr_t>(base + g_GameVars.offsets.ptr_PLAYER_DATA));
		if (g_GameData.playerPTR == NULL) {
			printf("[!] WorldCharMan::Update - FAILED; {playerPTR}\n\n");
			return;
		}
		//	CRASH PROTECTION TEST
		if ((pObject*)(mem.Read<uintptr_t>(g_GameData.playerPTR) + 0) == NULL) {
			return;
		}

		g_GameData.pEntityObjectBase = (pObject*)(mem.Read<uintptr_t>(g_GameData.playerPTR) + 0);
		if ((pChrData*)mem.Read<uintptr_t>(g_GameData.pEntityObjectBase->EntObjectPTR + 0x0) == NULL) {
			printf("[!]pEntityObjectBase}\n\n");
			return;
		}

		g_GameData.pCharData = *(pChrData*)mem.Read<uintptr_t>(g_GameData.pEntityObjectBase->EntObjectPTR + 0x0);
		g_GameData.pCharFall = (pChrFall*)mem.Read<uintptr_t>(g_GameData.pEntityObjectBase->EntObjectPTR + 0x28);
		g_GameData.pCharPhysics = (pChrPhysics*)mem.Read<uintptr_t>(g_GameData.pEntityObjectBase->EntObjectPTR + 0x68);

	}

	void ERGame::Update() {
		g_GameData.currentHP = mem.Read<uint32_t>(g_GameData.pPlayerHP);
		g_GameData.maxHP = mem.Read<uint32_t>(g_GameData.pPlayerMaxHP);


	}
}