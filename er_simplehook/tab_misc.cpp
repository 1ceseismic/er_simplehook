#include "ERGame.hpp"
#include "GameData.hpp"
#include "mem_utils.hpp"
#include "tab_misc.h"
#include <memory>

using namespace Tabs;

void Misc::Reset() {}

void Misc::Draw() {
	ImGui::Text("Miscelleanous stuff");
	ImGui::Separator();
	ImGui::Spacing();

	if (ImGui::Checkbox("pause game", &g_GameVars.isPaused)) {
		uintptr_t flag = g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_PAUSE_GAME;
		toggleFlag(flag);

	}

	if (ImGui::Checkbox("toggled player draw", &g_GameVars.drawPlayer)) {
		uintptr_t flag = g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_togdraw;
		toggleFlag(flag);
	}



	if (ImGui::Button("Kill player")) {

		PointerInfo& flaginfo = GetPtrInfo(g_GamePtrs.pKillCharacter);
		WriteValue(flaginfo, true);
	}


	static float animSpeedCached = 1.0f;
	animSpeedCached = Read<float>(g_GamePtrs.pAnimSpeed);
	ImGui::SliderFloat("speed (global anim)", &animSpeedCached, 0.1f, 30.0f);
	Write(g_GamePtrs.pAnimSpeed, animSpeedCached);

}