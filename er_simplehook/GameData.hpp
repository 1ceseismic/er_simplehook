#pragma once
#include "mem_utils.hpp"


#pragma pack(push, 1)
struct Vector3 {
	float x, y, z;
};

struct PlayerStats {
	char pad_0000[0x138];
	int currentHP;
	int maxHP;

};
#pragma pack(pop)


struct GamePointers {
	uintptr_t pWorldChrMan = 0;
	uintptr_t pGameDataMan = 0;
	uintptr_t pLocalPlayer = 0;

	uintptr_t pPlayerHP = 0;
	uintptr_t pPlayerMaxHP = 0;
	uintptr_t pPlayerSP = 0;
	uintptr_t pPlayerMaxSP = 0;
	uintptr_t pCoordinates = 0;
	uintptr_t pAnimation = 0;

	uint32_t currentHP = 0;
	uint32_t maxHP = 0;
	PlayerStats* pPlayerStats = nullptr;
	Vector3* pPlayerPosition = nullptr;
};

inline GamePointers g_GameData;