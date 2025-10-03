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

	PlayerStats* pPlayerStats = nullptr;
	Vector3* pPlayerPosition = nullptr;
};

inline GamePointers g_GameData;