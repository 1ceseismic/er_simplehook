#include "ERGame.hpp"
#include "GameData.hpp"
#include "mem_utils.hpp"
#include "tab_misc.h"
#include <memory>

using namespace Tabs;

static std::vector<std::string>setfpsaob{};
static uintptr_t fpssig = 0;

void Misc::Reset() {
	std::cout << "Reset() /init misc tab" << std::endl;
	setfpsaob = { "c7", "?", "?", "89", "88", "88", "3c", "eb", "?", "89", "?", "18", "eb", "?", "89", "?", "18", "c7" };
	fpssig = mem.FindSignature(g_GameVars.m_ModuleBase, mem.getModuleSize(), setfpsaob);

	float frametime = (1000 / 85) / 1000;
	std::vector<unsigned char> frametimeBytes(sizeof(float), 0);
	memcpy(&frametimeBytes[0], &frametime, 4);

	patch_customFPS.Initialize(fpssig + 3, frametimeBytes);

	std::cout << "fpssig+3: " << fpssig + 3 << std::endl;
	std::cout << "hardcoded setfps RVA: " << std::hex << g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_SET_FPS << std::endl;
	Patch((BYTE*)g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_UNLOCK_FPS, (BYTE*)"\xC7\x45\xEF\x00\x00\x00\x00", 7);

}

void Misc::Draw() {
	ImGui::Text("Miscelleanous stuff");
	ImGui::Separator();
	ImGui::Spacing();

	ImGui::Text("Current fps: %f", g_GameVars.curFPS);
	ImGui::SameLine();
	ImGui::Text("limited: %d", !g_GameVars.FPS_custom);
	ImGui::SameLine();
	ImGui::Text(" set Max: %f", g_GameVars.desiredMax);

	if (ImGui::BeginTable("flags_grid", 3)) {
		ImGui::TableNextColumn();

		if (ImGui::Checkbox("pause game", &g_GameVars.isPaused)) {
			uintptr_t flag = g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_PAUSE_GAME;
			toggleValue(&flag);
		}


		if (ImGui::Checkbox("Disable Rune Loss", &g_GameVars.RuneLossDisabled)) {
			//patch_runeLoss.Initialize(g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_RUNE_LOSS + 3, { 0x90,0x90,0x90,0x90,0x90 });
			patch_runeLoss.Toggle(&g_GameVars.RuneLossDisabled);
		}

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


	if (ImGui::Checkbox("CUSTOM FPS ", &g_GameVars.FPS_custom)) {

		patch_customFPS.Toggle(g_GameVars.FPS_custom);

		std::cout << "[+] FPS LIMIT TOGGLED: " << g_GameVars.FPS_custom << std::endl;
	}
}
