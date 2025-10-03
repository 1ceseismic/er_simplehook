#pragma once
#include <memory>
namespace ER
{
	class ERGame {
	public:
		void Init();
		void Update();
	};

} //namespace ER

inline std::unique_ptr<ER::ERGame> g_eldenGame;


