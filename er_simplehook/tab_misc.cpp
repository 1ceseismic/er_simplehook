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
		toggleFlag(&flag);
	}

	if (ImGui::Checkbox("Disable AI", &g_GameVars.disableAI)) {
		uintptr_t flag = g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_NO_UPDATE_AI;
		toggleFlag(&flag);
	}

	if (ImGui::Checkbox("toggle player draw", &g_GameVars.drawPlayer)) {
		//PointerInfo& flag = mem.GetPtrInfo(&g_GamePtrs.pDrawPlayer);
		toggleValue(&g_GamePtrs.pDrawPlayer);
	}

	if (ImGui::Checkbox("Invincibility", &g_GameVars.Invincible)) {
		//PointerInfo& flag = mem.GetPtrInfo(&g_GamePtrs.pDrawPlayer);
		toggleValue(&g_GamePtrs.pNoDead);
	}


	if (ImGui::Button("Kill player")) {
		PointerInfo& flaginfo = mem.GetPtrInfo(&g_GamePtrs.pKillCharacter);
		WriteValue(flaginfo, true);
	}


	static float animSpeedCached = 1.0f;
	animSpeedCached = Read<float>(g_GamePtrs.pAnimSpeed);
	ImGui::SliderFloat("speed (global anim)", &animSpeedCached, 0.1f, 30.0f);
	Write(g_GamePtrs.pAnimSpeed, animSpeedCached);


	ImGui::Checkbox("CUSTOM FPS: ", &g_GameVars.b_FPS);
	if (g_GameVars.b_FPS) {
		ImGui::SameLine();
		ImGui::SetNextItemWidth(50);
		ImGui::InputFloat("##", &g_GameVars.f_FPS, 0, 999);
		ImGui::SameLine();
		if (ImGui::Button("+"))
			g_GameVars.f_FPS = g_GameVars.f_FPS + 1;
		ImGui::SameLine();
		if (ImGui::Button("-"))
			g_GameVars.f_FPS = g_GameVars.f_FPS - 1;
		ImGui::SameLine();
		if (ImGui::Button("RESET"))
			g_GameVars.f_FPS = 60;
	}
}