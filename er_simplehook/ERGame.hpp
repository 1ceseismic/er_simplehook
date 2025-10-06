#pragma once
#include "mem_utils.hpp"
#include <memory>
namespace ER
{
	class ERGame {
	public:
		void Init();
		void Update();
		void UpdateGPlayerPos();
	};

} //namespace ER

static MemManager& mem = MemManager::Get();

inline std::unique_ptr<ER::ERGame> g_eldenGame;


