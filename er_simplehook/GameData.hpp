#pragma once
#include "mem_utils.hpp"
#include <sstream>

struct Vector3 {
	float x, y, z;

	std::string toString() const {
		std::stringstream ss;
		ss << x << " " << y << " " << z;
		return ss.str();
	}
};

struct Vector2 {
	float x, y;
};

struct PlayerStats {
	char pad_0000[0x138];
	int currentHP;
	int maxHP;
};

struct Offsets {
	int ptr_DEBUG_FLAGS = 0x3C4FB40;
	int ptr_CHR_DEBUG_FLAGS = 0x3D661A0;
	int ptr_NBOTT_W2S = 0x3C482C8;
	int ptr_PLAYER_DATA = 0x3A18D80;
	int ptr_W2S_FUNCTION = 0x0753CE0;
	int ptr_FMV_SKIP = 0x0A9970E;

	int ptr_SET_FPS = 0xE82B00;
	int ptr_UNLOCK_FPS = 0x595031;

	int ptr_PAUSE_GAME = 0xAF84B4;
	int ptr_RUNE_LOSS = 0x59502E;
	int ptr_INFJUMP = 0x4105B1;

	//chracter debug falgs
	int ptr_NO_DEAD = ptr_CHR_DEBUG_FLAGS + 0;
	int ptr_NO_DEAD_HORSE = ptr_CHR_DEBUG_FLAGS + 1;
	int ptr_ONEHITKILL = ptr_CHR_DEBUG_FLAGS + 2;
	int ptr_UNLIM_CONSUME = ptr_CHR_DEBUG_FLAGS + 3;
	int ptr_UNLIM_STAMINA = ptr_CHR_DEBUG_FLAGS + 4;
	int ptr_UNLIM_FP = ptr_CHR_DEBUG_FLAGS + 5;
	int ptr_INVISIBLE = ptr_CHR_DEBUG_FLAGS + 8;
	int ptr_FORCE_PARRY = ptr_CHR_DEBUG_FLAGS + 19;
	int ptr_NO_UPDATE_AI = ptr_CHR_DEBUG_FLAGS + 15;

};


//	PLAYER
struct pObject {
	char pad_0000[8];	//0x0000
	int LOCALID;	//0x0008
	char pad_000C[84];	//0x000C
	int PARAMID;	//0x0060
	char pad_0064[8];	//0x0064
	char ALLIANCE;	//0x006C
	char pad_006D[7];	//0x006D
	unsigned __int16 GLOBALID;	//0x0074
	char pad_0076[282];	//0x0076
	unsigned __int64 EntObjectPTR;	//0x0190
};	//Size: 0x0198

struct pChrData {
	char pad_0000[312];	//0x0000
	int Health;	//0x0138
	int MaxHealth;	//0x013C
	int BaseMaxHealth;	//0x0140
	int unk;	//0x0144
	int Mana;	//0x0148
	int MaxMan;	//0x014C
	int BaseMaxMana;	//0x0150
	int Stamina;	//0x0154
	int MaxStamina;	//0x0158
	int BaseMaxStamina;	//0x015C
};	//Size: 0x0160

struct pChrPhysics {
	char pad_0000[84];	//0x0000
	float Azimuth;	//0x0054
	char pad_0058[24];	//0x0058
	Vector3 Position;	//0x0070
};	//Size: 0x007C

struct pChrFall {
	char pad_0000[6404];	//0x0000
	bool DrawSkeleton;	//0x1904
};	//Size: 0x1905


//	ENTITIES
struct EntObject {
	char pad_0000[8];	//0x0000
	int LOCALID;	//0x0008
	char pad_000C[84];	//0x000C
	int PARAMID;	//0x0060
	char pad_0064[8];	//0x0064
	char ALLIANCE;	//0x006C
	char pad_006D[7];	//0x006D
	unsigned __int16 GLOBALID;	//0x0074
	char pad_0076[282];	//0x0076
	unsigned __int64 EntObjectPTR;	//0x0190
};	//Size: 0x0198

struct ChrData {
	char pad_0000[312]; // 0x0000
	int Health;	//0x0138
	int MaxHealth;	//0x013C
	int BaseMaxHealth;	//0x0140
	int unk;	//0x0144
	int Mana;	//0x0148
	int MaxMan;	//0x014C
	int BaseMaxMana;	//0x0150
	int Stamina;	//0x0154
	int MaxStamina;	//0x0158
	int BaseMaxStamina;	//0x015C
};	//Size: 0x0160

struct ChrTimeAct {
	char pad_0000[64]; // 0x0000
	int32_t Animation; // 0x0040
};	//Size: 0x0040

struct ChrPhysics {
	char pad_0000[84];	//0x0000
	float Azimuth;	//0x0054
	char pad_0058[24];	//0x0058
	Vector3 Position;	//0x0070
};	//Size: 0x007C

struct ChrFall {
	char pad_0000[6404];	//0x0000
	bool DrawSkeleton;	//0x1904
};	//Size: 0x1905

struct ChrDbgFlags { //will manually scan/implement later

};


struct GamePointers {
	uintptr_t pWorldChrMan = 0;
	uintptr_t pGameDataMan = 0;
	uintptr_t pLocalPlayer = 0;
	uintptr_t pCSFlipper = 0;
	uintptr_t pLocalPlayerOffset = 0;
	uintptr_t pNetManImp = 0;
	uintptr_t pPlayerTransform = 0;
	uintptr_t pLockCamParam = 0;
	uintptr_t pLockCamParamData = 0;

	uintptr_t pDeathCount = 0;
	uintptr_t pPlayerHP = 0;
	uintptr_t pPlayerMaxHP = 0;
	uintptr_t pPlayerSP = 0;
	uintptr_t pPlayerMaxSP = 0;

	uintptr_t pXGlobal = 0;
	uintptr_t pYGlobal = 0;
	uintptr_t pZGlobal = 0;
	uintptr_t pXLocal = 0;
	uintptr_t pYLocal = 0;
	uintptr_t pZLocal = 0;


	//debug flag pointers 
	// (should probably support them natively instead of replicating here)

	uintptr_t pPlayerGravDisable = 0;
	uintptr_t pUnlimConsumables = 0;
	uintptr_t pNoDead = 0;
	uintptr_t pOnePunchMan = 0;
	uintptr_t pNoDeadHorse = 0;
	uintptr_t pUnlimStamina = 0;
	uintptr_t pUnlimFP = 0;
	uintptr_t pInvis = 0;
	uintptr_t pForceParry = 0;
	uintptr_t pDrawPlayer = 0;
	uintptr_t pAnimSpeed = 0;
	uintptr_t pAnimation = 0;
	uintptr_t pKillCharacter = 0;
	uintptr_t pPlayerNoDmg = 0;
	uintptr_t pCamFovY = 0;

	uintptr_t playerPTR{};
	pObject* pEntityObjectBase{};
	pChrPhysics* pCharPhysics{};
	PlayerStats* pPlayerStats{};
	Vector3* curPosition{};
	pChrData* pCharData{};
	pChrFall* pCharFall{};



	EntObject* EntityObjectBase[1000];
	ChrData* CharData[1000];				// {};		//	*(uintptr_t*)EntityObjectBase->EntObjectPTR + 0x0;
	ChrTimeAct* CharTimeAct[1000];			// {};		//	*(uintptr_t*)CharData->CharTimeActModulePtr;
	ChrPhysics* CharPhysics[1000];			// {};		//	*(uintptr_t*)EntityObjectBase->EntObjectPTR + 0x68;
	ChrFall* CharFall[1000];

};


struct GameVariables {
	Offsets offsets;
	uintptr_t m_ModuleBase = 0;

	bool plyrGravDisable = false;
	bool unlimConsumables = false;
	bool oneHitKill = false;
	bool Invincible = false;
	bool InvincibleHorse = false;
	bool UnlimStamina = false;
	bool UnlimFP = false;
	bool Invisibility = false;
	bool ForceParry = false;
	bool isPaused = false;
	bool RuneLossDisabled = false;
	bool infjumpEnable = false;
	bool drawPlayer = true;
	float animSpeed = 1.0f;
	int animPlayer = 0;
	bool playerNoDmg = false;
	bool disableAI = false;

	uint32_t deathCount = 0;
	uint32_t currentHP = 0;
	uint32_t maxHP = 0;

	float fov = 48.0f;
	bool FPS_custom = false;
	float curFPS = 0.0f;
	float desiredMaxFPS = 85.0f;

	Vector3 playerGPos{};
	Vector3 playerLPos{};

	float Matrix[16];
	std::vector<Vector3> saved_tps{};
};

inline GamePointers g_GamePtrs;
inline GameVariables g_GameVars;
inline MemoryPatch patch_runeLoss;
inline MemoryPatch patch_customFPS;
inline MemoryPatch patch_infiniteJump;