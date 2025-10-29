#pragma once
#include "GameData.hpp"
#include "mem_utils.hpp"
#include "utils.hpp"
#include <memory>

namespace ER
{
	class ERGame {
	public:
		void Init();
		void Update();
		void RescanOnDeath();
		void UpdateGPlayerPos();
		void TPTO(Vector3 newPos);
		void ESP(float dist);
		int tp_wait_time_ms = 1500;
	};

} //namespace ER

static MemManager& mem = MemManager::Get();
inline std::unique_ptr<ER::ERGame> g_eldenGame;


