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
		g_GamePtrs.pLocalPlayerOffset = mem.ResolveAddress("LocalPlayerOffset");
		g_GamePtrs.pLockCamParam = mem.ResolveStaticBase("LockCamParam");
		g_GamePtrs.pLockCamParamData = mem.ResolveAddress("LCPData");


		g_GamePtrs.pNetManImp = mem.ResolveStaticBase("NetManImp");
		g_GamePtrs.pPlayerTransform = mem.ResolveAddress("PlayerTransformComponent");
		g_GamePtrs.pCharData = (pChrData*)mem.ResolveAddress("PlayerStatsComponent");

		g_GamePtrs.pPlayerHP = mem.ResolveAddress("PlayerHP");
		g_GamePtrs.pPlayerMaxHP = mem.ResolveAddress("PlayerMaxHP");
		g_GamePtrs.pPlayerGravDisable = mem.ResolveAddress("PlayerGravity");
		g_GamePtrs.pAnimSpeed = mem.ResolveAddress("PlayAnimSpeed");
		g_GamePtrs.pUnlimConsumables = (uintptr_t)(base + g_GameVars.offsets.ptr_UNLIM_CONSUME);
		g_GamePtrs.pNoDead = (uintptr_t)(base + g_GameVars.offsets.ptr_NO_DEAD);
		g_GamePtrs.pNoDeadHorse = (uintptr_t)(base + g_GameVars.offsets.ptr_NO_DEAD_HORSE);
		g_GamePtrs.pUnlimStamina = (uintptr_t)(base + g_GameVars.offsets.ptr_UNLIM_STAMINA);
		g_GamePtrs.pUnlimFP = (uintptr_t)(base + g_GameVars.offsets.ptr_UNLIM_FP);
		g_GamePtrs.pInvis = (uintptr_t)(base + g_GameVars.offsets.ptr_INVISIBLE);
		g_GamePtrs.pForceParry = (uintptr_t)(base + g_GameVars.offsets.ptr_FORCE_PARRY);
		//g_GamePtrs.pDrawPlayer = mem.ResolveBASE("ToggleDraw");

		g_GamePtrs.pXGlobal = mem.ResolveAddress("xGlobal");
		g_GamePtrs.pYGlobal = mem.ResolveAddress("yGlobal");
		g_GamePtrs.pZGlobal = mem.ResolveAddress("zGlobal");

		g_GamePtrs.pXLocal = mem.ResolveAddress("xPlayer");
		g_GamePtrs.pYLocal = mem.ResolveAddress("yPlayer");
		g_GamePtrs.pZLocal = mem.ResolveAddress("zPlayer");


		std::cout << "WorldChrMan is at: 0x" << std::hex << g_GamePtrs.pWorldChrMan << std::endl;
		std::cout << "LocalPlayer is at: 0x" << std::hex << g_GamePtrs.pLocalPlayer << std::endl;
		std::cout << "LocalPlayerOffset is at: 0x" << std::hex << g_GamePtrs.pLocalPlayerOffset << std::endl;

		std::cout << "PlayerStatsComponent is at: 0x" << std::hex << (uintptr_t)g_GamePtrs.pCharData << std::dec << std::endl;
		std::cout << "pXGlobal is at: 0x" << std::hex << g_GamePtrs.pXGlobal << std::endl;
		std::cout << "pYGlobal is at: 0x" << std::hex << g_GamePtrs.pYGlobal << std::endl;
		std::cout << "pZGlobal is at: 0x" << std::hex << g_GamePtrs.pZGlobal << std::endl;

		std::cout << "pUnlimConsumables is at: 0x" << std::hex << g_GamePtrs.pUnlimConsumables << std::endl;
		std::cout << "pLockCamParam is at: 0x" << std::hex << g_GamePtrs.pLockCamParam << std::endl;

		//uintptr_t fov_addr = g_GamePtrs.pLockCamParamData + 80;
		//float fov = Read<float>(base + 0x7FF4BF3D0F74);

		//std::cout << "fov " << fov << std::endl;

		uintptr_t flagsbase = g_GamePtrs.pWorldChrMan + 0x10EF8;
		uintptr_t before_onecfive = Read<uintptr_t>(flagsbase);
		uintptr_t addr_after_zerooff = Read<uintptr_t>(before_onecfive + 0x0);
		uintptr_t addr_at_onecfive = addr_after_zerooff + 0x1C5;

		std::cout << "before_onecfive at: " << std::hex << before_onecfive << "\n";
		std::cout << "addr_after_zerooff at: " << std::hex << addr_after_zerooff << "\n";
		std::cout << "byte_of_stars at: " << std::hex << addr_at_onecfive << "\n";

		//toggleBit(killchar, 7);
		std::cout << "killchar enabled?: " << ReadBit(addr_at_onecfive, 7) << "\n";
		toggleBit(addr_at_onecfive, 7);
		std::cout << "killchar AFTER SET: " << ReadBit(addr_at_onecfive, 7) << "\n";

	}

	void ERGame::Update() {
		UpdateGPlayerPos();
		g_GamePtrs.pUnlimConsumables = (uintptr_t)(g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_UNLIM_CONSUME);
		g_GameVars.currentHP = Read<uint32_t>(g_GamePtrs.pPlayerHP);
		g_GameVars.maxHP = Read<uint32_t>(g_GamePtrs.pPlayerMaxHP);
		g_GameVars.plyrGravDisable = Read<bool>(g_GamePtrs.pPlayerGravDisable);
		g_GameVars.unlimConsumables = Read<bool>(g_GamePtrs.pUnlimConsumables);
		g_GameVars.Invincible = Read<bool>(g_GamePtrs.pNoDead);
		g_GameVars.InvincibleHorse = Read<bool>(g_GamePtrs.pNoDeadHorse);
		g_GameVars.UnlimStamina = Read<bool>(g_GamePtrs.pUnlimStamina);
		g_GameVars.UnlimFP = Read<bool>(g_GamePtrs.pUnlimFP);
		g_GameVars.Invisibility = Read<bool>(g_GamePtrs.pInvis);
		g_GameVars.ForceParry = Read<bool>(g_GamePtrs.pForceParry);
		g_GameVars.isPaused = Read<bool>(g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_PAUSE_GAME);
		g_GameVars.animSpeed = Read<bool>(g_GamePtrs.pAnimSpeed);
		//g_GameVars.infjump = Read <bool>(g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_INFJUMP);
		//g_GameVars.drawPlayer = (bool)Read<std::byte>(g_GamePtrs.pDrawPlayer);
	}

	void ERGame::UpdateGPlayerPos() {

		//g_GamePtrs.pXGlobal = mem.ResolveAddress("xGlobal");
		//g_GamePtrs.pYGlobal = mem.ResolveAddress("yGlobal");
		//g_GamePtrs.pZGlobal = mem.ResolveAddress("zGlobal");
		//g_GamePtrs.pXLocal = mem.ResolveAddress("xPlayer");
		//g_GamePtrs.pYLocal = mem.ResolveAddress("yPlayer");
		//g_GamePtrs.pZLocal = mem.ResolveAddress("zPlayer");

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

	void ERGame::toggleFlag(uintptr_t& flagptr) {

		if (!flagptr) {
			std::cout << "flag passed to toggleFlag is null, returning \n";
			return;
		}

		bool newFlagState = Read<bool>(flagptr) == 0 ? 1 : 0;
		std::cout << "new flag val: " << newFlagState << "\n";

		std::cout << "toggleflag passed flagptr: " << flagptr << "\n";
		Write(flagptr, newFlagState);
		std::cout << "read flag post-write: " << Read<bool>(flagptr) << "\n";

	}
}