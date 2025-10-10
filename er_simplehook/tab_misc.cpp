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


	if (ImGui::BeginTable("flags_grid", 3)) {
		ImGui::TableNextColumn();

		if (ImGui::Checkbox("pause game", &g_GameVars.isPaused)) {
			uintptr_t flag = g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_PAUSE_GAME;
			toggleValue(&flag);
		}


		ImGui::Checkbox("Disable Rune Loss", &g_GameVars.RuneLossDisabled);

		if (ImGui::Checkbox("Disable AI", &g_GameVars.disableAI)) {
			uintptr_t flag = g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_NO_UPDATE_AI;
			toggleValue(&flag);
		}

		if (ImGui::Checkbox("toggle player draw", &g_GameVars.drawPlayer)) {
			toggleValue(&g_GamePtrs.pDrawPlayer);
		}

		ImGui::TableNextColumn();

		if (ImGui::Button("Kill player")) {
			PointerInfo* flaginfo = mem.GetPtrInfo(&g_GamePtrs.pKillCharacter);
			WriteValue(*flaginfo, true);
		}

		ImGui::EndTable();
	}


	static float animSpeedCached = 1.0f;
	animSpeedCached = Read<float>(g_GamePtrs.pAnimSpeed);
	ImGui::SliderFloat("speed (global anim)", &animSpeedCached, 0.1f, 30.0f);
	Write(g_GamePtrs.pAnimSpeed, animSpeedCached);

	static float camFovYCached = 48.0f;
	camFovYCached = Read<float>(g_GamePtrs.pLockCamParamData + 0x14);
	ImGui::SliderFloat("camfovY ", &camFovYCached, 1.0f, 200.0f);
	Write(g_GamePtrs.pLockCamParamData + 0x14, camFovYCached);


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