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

		if (!wcm_BasePtr) {
			std::cerr << "invalid worldchrman base pointer \n";
			return;
		}

		uint32_t Begin = Read<uint32_t>(wcm_BasePtr);
		uint32_t Finish = Read<uint32_t>(wcm_BasePtr + 0x8);
		int arraySIZE = (Finish - Begin) / 8;

		if (arraySIZE == NULL) {
			printf("[!] WorldCharMan::Update - FAILED; {array}\n\n");
			return;
		}
		printf("arraySIZE: %d \n", arraySIZE);

		//g_GameData.pLocalPlayer = Read<uintptr_t>(wcm_BasePtr + 0x1E508);

		g_GameData.playerPTR = (Read<uintptr_t>(wcm_BasePtr + 0x1E508));
		if (g_GameData.playerPTR == NULL) {
			printf("[!] WorldCharMan::Update - FAILED; {playerPTR}\n\n");
			return;
		}


		//CRASH PROTECTION TEST
		//if ((pObject*)(Read<uintptr_t>(g_GameData.playerPTR) + 0) == NULL) {
		//	std::cout << "CRASH PROTECTION TEST NULL (FAILED) \n";
		//	return;
		//}


		g_GameData.pEntityObjectBase = (pObject*)(Read<uintptr_t>(g_GameData.playerPTR) + 0x190 + 0x0);

		g_GameData.pCharData = (pChrData*)Read<uintptr_t>(g_GameData.pEntityObjectBase->EntObjectPTR);

		//	HEALTH CHECK
		if (g_GameData.pCharData == nullptr || g_GameData.pCharData->Health == NULL) {
			std::cout << " health check NOT fine \n";

			return;
		} else {
			std::cout << " health check is fine \n";
		}

		g_GameData.pCharFall = (pChrFall*)Read<uintptr_t>(g_GameData.pEntityObjectBase->EntObjectPTR + 0x28);
		g_GameData.pCharPhysics = (pChrPhysics*)Read<uintptr_t>(g_GameData.pEntityObjectBase->EntObjectPTR + 0x68);


		/// LOOP
		int count = 0;
		for (int i = 0; i <= arraySIZE - 1; i = i + 1) {
			g_GameData.EntityObjectBase[i] = (EntObject*)*(uintptr_t*)(Read<uintptr_t>(wcm_BasePtr) + i * 8);//EntityBranch

			if (g_GameData.EntityObjectBase[i]->EntObjectPTR == NULL) {
				return;
			}
			g_GameData.CharData[i] = (ChrData*)Read<uintptr_t>(g_GameData.EntityObjectBase[i]->EntObjectPTR + 0x0);

			if ((ChrTimeAct*)Read<uintptr_t>(g_GameData.EntityObjectBase[i]->EntObjectPTR + 0x18) == NULL)	//	Get animation information
			{
				return;
			}
			g_GameData.CharTimeAct[i] = (ChrTimeAct*)Read<uintptr_t>(g_GameData.EntityObjectBase[i]->EntObjectPTR + 0x18);

			if ((ChrFall*)Read<uintptr_t>((uintptr_t)g_GameData.EntityObjectBase[i]->EntObjectPTR + 0x28) == NULL) {
				return;
			}
			g_GameData.CharFall[i] = (ChrFall*)Read<uintptr_t>((uintptr_t)g_GameData.EntityObjectBase[i]->EntObjectPTR + 0x28);

			if ((ChrPhysics*)Read<uintptr_t>((uintptr_t)g_GameData.EntityObjectBase[i]->EntObjectPTR + 0x68) == NULL) {
				return;
			}
			g_GameData.CharPhysics[i] = (ChrPhysics*)Read<uintptr_t>((uintptr_t)g_GameData.EntityObjectBase[i]->EntObjectPTR + 0x68);
			count++;


			std::cout << ("EntityObjectBase: %p\n", g_GameData.EntityObjectBase);
			std::cout << ("CharData: %p\n", g_GameData.CharData[i]);
			std::cout << ("CharFall: %p\n", g_GameData.CharFall[i]);
			std::cout << ("CharPhsyics: %p\n", g_GameData.CharPhysics[i]);
			std::cout << ("---------------------------------------------\n\n");

		}

	}

	void ERGame::Update() {
		g_GameData.currentHP = Read<uint32_t>(g_GameData.pPlayerHP);
		g_GameData.maxHP = Read<uint32_t>(g_GameData.pPlayerMaxHP);

	}
}