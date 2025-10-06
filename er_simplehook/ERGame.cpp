#include "ERGame.hpp"
#include "GameData.hpp"
#include "json.hpp"
#include "logger.h"
#include "mem_utils.hpp"
#include <cmath>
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

		uintptr_t wcm_base = mem.ResolveStaticBase("WorldChrMan");
		std::cout << "value at wcm_base = " << wcm_base << "\n";
		auto wcm_BasePtr = Read<uint64_t>(wcm_base) + 0x1F1B0;

		g_GamePtrs.pWorldChrMan = mem.ResolveStaticBase("WorldChrMan");
		g_GamePtrs.pLocalPlayer = mem.ResolveAddress("LocalPlayer");
		g_GamePtrs.pNetManImp = mem.ResolveStaticBase("NetManImp");
		g_GamePtrs.pPlayerTransform = mem.ResolveAddress("PlayerTransformComponent");
		g_GamePtrs.pCharData = (pChrData*)mem.ResolveAddress("PlayerStatsComponent");;

		std::cout << "WorldChrMan is at: 0x" << std::hex << g_GamePtrs.pWorldChrMan << std::endl;
		std::cout << "LocalPlayer is at: 0x" << std::hex << g_GamePtrs.pLocalPlayer << std::endl;
		std::cout << "PlayerStatsComponent is at: 0x" << std::hex << (uintptr_t)g_GamePtrs.pCharData << std::dec << std::endl;

		//simple sanity test
		g_GamePtrs.pPlayerHP = mem.ResolveAddress("PlayerHP");
		g_GamePtrs.pPlayerMaxHP = mem.ResolveAddress("PlayerMaxHP");
		g_GamePtrs.pXGlobal = mem.ResolveAddress("xGlobal");
		g_GamePtrs.pYGlobal = mem.ResolveAddress("yGlobal");
		g_GamePtrs.pZGlobal = mem.ResolveAddress("zGlobal");
		float x = Read<float_t>(g_GamePtrs.pXGlobal);
		float y = Read<float_t>(g_GamePtrs.pYGlobal);
		float z = Read<float_t>(g_GamePtrs.pZGlobal);
		printf("g_GamePtrs.pXGlobal (X): %f \n", x);
		printf("g_GamePtrs.pXGlobal (Y): %f \n", y);
		printf("g_GamePtrs.pXGlobal (Z): %f \n", z);
		std::cout << "pXGlobal is at: 0x" << std::hex << g_GamePtrs.pXGlobal << std::endl;
		std::cout << "pYGlobal is at: 0x" << std::hex << g_GamePtrs.pYGlobal << std::endl;
		std::cout << "pZGlobal is at: 0x" << std::hex << g_GamePtrs.pZGlobal << std::endl;
	}

	void ERGame::Update() {
		UpdateGPlayerPos();
		g_GamePtrs.pPlayerHP = mem.ResolveAddress("PlayerHP");
		g_GamePtrs.pPlayerMaxHP = mem.ResolveAddress("PlayerMaxHP");

		g_GameVars.currentHP = Read<uint32_t>(g_GamePtrs.pPlayerHP);
		g_GameVars.maxHP = Read<uint32_t>(g_GamePtrs.pPlayerMaxHP);

	}

	void ERGame::UpdateGPlayerPos() {

		g_GamePtrs.pXGlobal = mem.ResolveAddress("xGlobal");
		g_GamePtrs.pYGlobal = mem.ResolveAddress("yGlobal");
		g_GamePtrs.pZGlobal = mem.ResolveAddress("zGlobal");

		float x = Read<float_t>(g_GamePtrs.pXGlobal);
		float y = Read<float_t>(g_GamePtrs.pYGlobal);
		float z = Read<float_t>(g_GamePtrs.pZGlobal);

		//printf("auto x %f", x);
		g_GameVars.playerPos = { x,y,z };
		g_GameVars.playerX = x;
		g_GameVars.playerY = y;
		g_GameVars.playerZ = z;
	}
}