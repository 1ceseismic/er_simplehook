#include "ERGame.hpp"
#include "GameData.hpp"
#include "json.hpp"
#include "logger.h"
#include "mem_utils.hpp"
#include <chrono>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <thread>

namespace ER
{
	void ERGame::Init() {
		std::cout << "initialisng ERGAME\n";
		mem = MemManager::Get();
		uintptr_t base = mem.GetModuleBaseAddress();
		g_GameVars.m_ModuleBase = base;
		std::cout << "ergame init module base: 0x" << std::hex << base << "\n";

		if (!mem.Load("addresses.json")) {
			std::cerr << "failed to load addresses.json\n";
			return;
		}

		mem.ResolveStaticBase("WorldChrMan", &g_GamePtrs.pWorldChrMan);
		mem.ResolveAddress("LocalPlayer", &g_GamePtrs.pLocalPlayer);
		mem.ResolveAddress("LocalPlayerOffset", &g_GamePtrs.pLocalPlayerOffset);
		mem.ResolveStaticBase("LockCamParam", &g_GamePtrs.pLockCamParam);
		mem.ResolveAddress("LCPData", &g_GamePtrs.pLockCamParamData);
		mem.ResolveStaticBase("CSFlipper", &g_GamePtrs.pCSFlipper);
		mem.ResolveStaticBase("NetManImp", &g_GamePtrs.pNetManImp);
		mem.ResolveAddress("PlayerTransformComponent", &g_GamePtrs.pPlayerTransform);
		mem.ResolveAddress("PlayerTransformComponent", &g_GamePtrs.pPlayerTransform);
		mem.ResolveAddress("PlayerHP", &g_GamePtrs.pPlayerHP);
		mem.ResolveAddress("PlayerMaxHP", &g_GamePtrs.pPlayerMaxHP);
		mem.ResolveAddress("PlayerGravity", &g_GamePtrs.pPlayerGravDisable);
		mem.ResolveAddress("PlayAnimSpeed", &g_GamePtrs.pAnimSpeed);
		mem.ResolveAddress("PlayerAnimation", &g_GamePtrs.pAnimation);
		mem.ResolveAddress("KillCharacter", &g_GamePtrs.pKillCharacter);
		mem.ResolveAddress("ToggleDraw", &g_GamePtrs.pDrawPlayer);
		mem.ResolveAddress("PlayerNoDamage", &g_GamePtrs.pPlayerNoDmg);

		g_GamePtrs.pCharData = (pChrData*)mem.ResolveAddress("PlayerStatsComponent", nullptr);
		g_GamePtrs.pUnlimConsumables = (uintptr_t)(base + g_GameVars.offsets.ptr_UNLIM_CONSUME);
		g_GamePtrs.pNoDead = (uintptr_t)(base + g_GameVars.offsets.ptr_NO_DEAD);
		g_GamePtrs.pOnePunchMan = (uintptr_t)(base + g_GameVars.offsets.ptr_ONEHITKILL);
		g_GamePtrs.pNoDeadHorse = (uintptr_t)(base + g_GameVars.offsets.ptr_NO_DEAD_HORSE);
		g_GamePtrs.pUnlimStamina = (uintptr_t)(base + g_GameVars.offsets.ptr_UNLIM_STAMINA);
		g_GamePtrs.pUnlimFP = (uintptr_t)(base + g_GameVars.offsets.ptr_UNLIM_FP);
		g_GamePtrs.pInvis = (uintptr_t)(base + g_GameVars.offsets.ptr_INVISIBLE);
		g_GamePtrs.pForceParry = (uintptr_t)(base + g_GameVars.offsets.ptr_FORCE_PARRY);

		mem.ResolveAddress("xGlobal", &g_GamePtrs.pXGlobal);
		mem.ResolveAddress("yGlobal", &g_GamePtrs.pYGlobal);
		mem.ResolveAddress("zGlobal", &g_GamePtrs.pZGlobal);

		mem.ResolveAddress("xPlayer", &g_GamePtrs.pXLocal);
		mem.ResolveAddress("yPlayer", &g_GamePtrs.pYLocal);
		mem.ResolveAddress("zPlayer", &g_GamePtrs.pZLocal);


		std::cout << "WorldChrMan points to: 0x" << std::hex << g_GamePtrs.pWorldChrMan << std::endl;
		std::cout << "LocalPlayer points to: 0x" << std::hex << g_GamePtrs.pLocalPlayer << std::endl;
		std::cout << "LocalPlayerOffset points to:: 0x" << std::hex << g_GamePtrs.pLocalPlayerOffset << std::endl;
		std::cout << "CSFlipper points to: 0x" << std::hex << g_GamePtrs.pCSFlipper << std::endl;

		std::cout << "PlayerStatsComponent points to: 0x" << std::hex << (uintptr_t)g_GamePtrs.pCharData << std::dec << std::endl;
		std::cout << "pXGlobal points to: 0x" << std::hex << g_GamePtrs.pXGlobal << std::endl;
		std::cout << "pYGlobal points to: 0x" << std::hex << g_GamePtrs.pYGlobal << std::endl;
		std::cout << "pZGlobal points to: 0x" << std::hex << g_GamePtrs.pZGlobal << std::endl;

		std::cout << "pUnlimConsumables points to: " << std::hex << g_GamePtrs.pUnlimConsumables << std::endl;
		std::cout << "pLockCamParam points to: " << std::hex << g_GamePtrs.pLockCamParam << std::endl;
		std::cout << "pLockCamParamDATA points to: " << std::hex << g_GamePtrs.pLockCamParamData << std::endl;

		std::cout << "pOnePunchMan points to: " << std::hex << g_GamePtrs.pOnePunchMan << std::endl;
		std::cout << "pForceParry points to: " << std::hex << g_GamePtrs.pForceParry << std::endl;
		std::cout << "ptr_RUNE_LOSS points to: " << std::hex << g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_RUNE_LOSS << std::endl;


		//std::cout << "fov read: " << Read<float_t>(g_GamePtrs.pLockCamParamData + 0x14) << "\n";
		//Write<float_t>(g_GamePtrs.pLockCamParamData + 0x14, 80.0f);
		//std::cout << "fov read AFTER WRITE: " << Read<float_t>(g_GamePtrs.pLockCamParamData + 0x14) << "\n";
		//std::vector<int> lockcamparam_sig = {
		//	0xD0, 0x62, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		//	0x01, 0x00, 0xA6, 0x00, 0x00, 0x00, 0x00, 0x00,
		//	0xD0, 0x62, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		//	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		//	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		//	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x85, 0x07,
		//	0x00, 0xD0, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00,
		//	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
		//};

		//uintptr_t lcp = mem.AOBScan(lockcamparam_sig);
		//std::cout << "lcp: " << lcp << "\n";

	//	std::vector<int> rune_loss = {
	//0x48, 0x8B, 0xD3, 0xE8, -1, -1, -1, -1, 0x48, 0x8B, 0x5C, 0x24,
	//0x20, 0x32, 0xC0, 0x48, 0x83, 0xC4, 0x28, 0xC3
	//	};
	//	uintptr_t rlp = mem.FindSignature(base, mem.getModuleSize(), rune_loss);

	//	std::cout << "lcp: " << rlp << "\n";

	}

	void ERGame::Update() {
		//updateFPS();

		UpdateGPlayerPos();
		g_GameVars.currentHP = Read<uint32_t>(g_GamePtrs.pPlayerHP);
		g_GameVars.maxHP = Read<uint32_t>(g_GamePtrs.pPlayerMaxHP);
		g_GameVars.animSpeed = Read<float>(g_GamePtrs.pAnimSpeed);

		g_GameVars.isPaused = Read<bool>(g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_PAUSE_GAME);
		//g_GameVars.RuneLossDisabled = Read<bool>(g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_RUNE_LOSS);
		g_GameVars.infjump = Read <bool>(g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_INFJUMP);

		g_GameVars.plyrGravDisable = Read<bool>(g_GamePtrs.pPlayerGravDisable);
		g_GameVars.unlimConsumables = Read<bool>(g_GamePtrs.pUnlimConsumables);
		g_GameVars.Invincible = Read<bool>(g_GamePtrs.pNoDead);
		g_GameVars.InvincibleHorse = Read<bool>(g_GamePtrs.pNoDeadHorse);
		g_GameVars.oneHitKill = Read<bool>(g_GamePtrs.pOnePunchMan);
		g_GameVars.UnlimStamina = Read<bool>(g_GamePtrs.pUnlimStamina);
		g_GameVars.UnlimFP = Read<bool>(g_GamePtrs.pUnlimFP);
		g_GameVars.Invisibility = Read<bool>(g_GamePtrs.pInvis);
		g_GameVars.ForceParry = Read<bool>(g_GamePtrs.pForceParry);
		g_GameVars.animPlayer = Read<bool>(g_GamePtrs.pAnimation);
		g_GameVars.drawPlayer = Read<bool>(g_GamePtrs.pDrawPlayer);
		g_GameVars.playerNoDmg = ReadValue(&g_GamePtrs.pPlayerNoDmg);

	}

	void ERGame::UpdateGPlayerPos() {
		float x = Read<float_t>(g_GamePtrs.pXGlobal);
		float y = Read<float_t>(g_GamePtrs.pYGlobal);
		float z = Read<float_t>(g_GamePtrs.pZGlobal);

		float xl = Read<float_t>(g_GamePtrs.pXLocal);
		float yl = Read<float_t>(g_GamePtrs.pYLocal);
		float zl = Read<float_t>(g_GamePtrs.pZLocal);

		g_GameVars.playerGPos = { x,y,z };
		g_GameVars.playerLPos = { xl,yl,zl };
	}



	void ERGame::TPTO(Vector3 newPos) {
		printf("TPTO called with newpos= %f, %f, %f \n", newPos.x, newPos.y, newPos.z);
		printf("cur global coords: %f, %f, %f \n", g_GameVars.playerGPos.x, g_GameVars.playerGPos.y, g_GameVars.playerGPos.z);
		printf("cur local coords: %f, %f, %f \n", g_GameVars.playerLPos.x, g_GameVars.playerLPos.y, g_GameVars.playerLPos.z);

		float new_x = newPos.x - (g_GameVars.playerGPos.x - g_GameVars.playerLPos.x);
		float new_y = (newPos.y - (g_GameVars.playerGPos.y + g_GameVars.playerLPos.y)) * -1;
		float new_z = newPos.z - (g_GameVars.playerGPos.z - g_GameVars.playerLPos.z);

		printf("Calculated newpos= %f, %f, %f \n", new_x, new_y, new_z);


		std::cout << "disabling grav & writing coords during safe tp...\n";
		Write(g_GamePtrs.pPlayerGravDisable, 1);
		timer(50);

		Write(g_GamePtrs.pXLocal, new_x);
		Write(g_GamePtrs.pYLocal, new_y);
		Write(g_GamePtrs.pZLocal, new_z);

		timer(tp_wait_time_ms);
		Write(g_GamePtrs.pPlayerGravDisable, 0);

		std::cout << "re-enabling grav\n";

	}

	void ERGame::updateFPS() {
		if (g_GameVars.c_FPS != g_GameVars.f_FPS) {
			return;
		}
		return;

	}
}