#include "ERGame.hpp"
#include "GameData.hpp"
#include "GuiWindow.h"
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
	static bool resetting = false;
	static size_t updatetimer = 0;
	void ERGame::Init() {
		std::cout << "initialisng ERGAME" << std::endl;
		mem = MemManager::Get();
		uintptr_t base = mem.GetModuleBaseAddress();
		g_GameVars.m_ModuleBase = base;
		std::cout << "ergame init module base: 0x" << std::hex << base << std::endl;

		if (!mem.Load("addresses.json")) {
			std::cerr << "failed to load addresses.json" << std::endl;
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
		mem.ResolveAddress("DeathCount", &g_GamePtrs.pDeathCount);
		mem.ResolveAddress("PlayerHP", &g_GamePtrs.pPlayerHP);
		mem.ResolveAddress("PlayerMaxHP", &g_GamePtrs.pPlayerMaxHP);
		mem.ResolveAddress("PlayerGravity", &g_GamePtrs.pPlayerGravDisable);
		mem.ResolveAddress("PlayAnimSpeed", &g_GamePtrs.pAnimSpeed);
		mem.ResolveAddress("PlayerAnimation", &g_GamePtrs.pAnimation);
		mem.ResolveAddress("KillCharacter", &g_GamePtrs.pKillCharacter);
		mem.ResolveAddress("ToggleDraw", &g_GamePtrs.pDrawPlayer);
		mem.ResolveAddress("PlayerNoDamage", &g_GamePtrs.pPlayerNoDmg);
		mem.ResolveAddress("fovptr1", &g_GamePtrs.pCamFovY);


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
		std::cout << "ptr_RUNE_LOSS points to: " << std::hex << g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_RUNE_LOSS + 3 << std::endl;

		std::cout << "inf jump poitns to: " << std::hex << g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_INFJUMP << std::endl;

		if (!patch_runeLoss.Initialize(g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_RUNE_LOSS + 3, { 0x90,0x90,0x90,0x90,0x90 })) {
			std::cout << "ERROR: rune loss patch FAILED" << std::endl;
		}

		if (!patch_infiniteJump.Initialize(g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_INFJUMP + 9, { 0x5C })) {
			std::cout << "ERROR: patch_infiniteJump FAILED" << std::endl;
		}
	}

	void ERGame::Update() {
		//updatetimer += 1;
		//if (updatetimer % 50 == 0) {
		//}
		//updateFPS();
		//int anim = Read<int>(mem.ResolveAddress("PlayerAnimation", &g_GamePtrs.pAnimation));
		//if (anim == 63000) {
		//	RescanOnDeath();


		//} else {
		//	std::cout << "animation (not 63000) : " << std::dec << Read<int>(g_GamePtrs.pAnimation) << "\n";
		//}

		/*if (g_GameVars.FPS_custom && g_GameVars.desiredMax != g_GameVars.setFPS) {
			UpdateFPS();
		}*/
		UpdateGPlayerPos();

		g_GameVars.deathCount = Read<uint32_t>(g_GamePtrs.pDeathCount);
		g_GameVars.currentHP = Read<uint32_t>(g_GamePtrs.pPlayerHP);
		g_GameVars.maxHP = Read<uint32_t>(g_GamePtrs.pPlayerMaxHP);
		g_GameVars.animSpeed = Read<float>(g_GamePtrs.pAnimSpeed);
		g_GameVars.animPlayer = Read<int>(g_GamePtrs.pAnimation);
		g_GameVars.isPaused = Read<bool>(g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_PAUSE_GAME);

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

		g_GameVars.drawPlayer = ReadValue(&g_GamePtrs.pDrawPlayer);
		g_GameVars.playerNoDmg = ReadValue(&g_GamePtrs.pPlayerNoDmg);
		g_GameVars.fov = Read<float_t>(g_GamePtrs.pCamFovY);

	}


	void ERGame::RescanOnDeath() {
		std::cout << " RESCAN ON DEATH  " << std::endl;
		Init();
		std::cout << " RESCAN FINISHED" << std::endl;
		while (Read<int>(g_GamePtrs.pAnimation) == 63000) {
		}
	}

	void ERGame::UpdateGPlayerPos() {

		mem.ResolveAddress("xGlobal", &g_GamePtrs.pXGlobal);
		mem.ResolveAddress("yGlobal", &g_GamePtrs.pYGlobal);
		mem.ResolveAddress("zGlobal", &g_GamePtrs.pZGlobal);

		mem.ResolveAddress("xPlayer", &g_GamePtrs.pXLocal);
		mem.ResolveAddress("yPlayer", &g_GamePtrs.pYLocal);
		mem.ResolveAddress("zPlayer", &g_GamePtrs.pZLocal);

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

		bool grav_alr_disabled = g_GameVars.plyrGravDisable;
		if (!grav_alr_disabled) {
			Write(g_GamePtrs.pPlayerGravDisable, 1);
			std::cout << "disabling grav & writing coords during safe tp..." << std::endl;
		} else {
			std::cout << "grav *alread disabled*, just writing coords for tp..." << std::endl;
		}
		timer(50);

		Write(g_GamePtrs.pXLocal, new_x);
		Write(g_GamePtrs.pYLocal, new_y);
		Write(g_GamePtrs.pZLocal, new_z);

		timer(tp_wait_time_ms);
		if (!grav_alr_disabled) {
			Write(g_GamePtrs.pPlayerGravDisable, 0);
			std::cout << "re-enabling grav" << std::endl;
		} //only toggle off grav if didnt have it on before (allows tp to mid-air)

	}

	void ERGame::ESP(float dist) {

		Vector2 size = { ImGui::GetMainViewport()->Size.x, ImGui::GetMainViewport()->Size.y };
		Vector2 pos = { (size.x / 2), (size.y / 2) };
		ImVec2 drawPos = { pos.x, 0 };
		uintptr_t ViewMatrix = mem.pToAddr(g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_NBOTT_W2S, { 0x60, 0x60, 0x420 });

		memcpy(g_GameVars.Matrix, (BYTE*)ViewMatrix, sizeof(g_GameVars.Matrix));
	}

}