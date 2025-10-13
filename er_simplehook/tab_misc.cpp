#include "ERGame.hpp"
#include "GameData.hpp"
#include "mem_utils.hpp"
#include "tab_misc.h"
#include <memory>

using namespace Tabs;

static std::vector<std::string> limitaob{};
static uintptr_t limitsig = 0;
static std::vector<std::string>setfpsaob{};
static uintptr_t fpssig = 0;

void Misc::Reset() {
	std::cout << "Reset() /init misc tab \n";
	limitaob = { "c7", "?", "ef", "3c", "00", "00", "00", "c7", "?", "f3", "01", "00", "00", "00" };
	limitsig = mem.FindSignature(g_GameVars.m_ModuleBase, mem.getModuleSize(), limitaob);
	setfpsaob = { "c7", "?", "?", "89", "88", "88", "3c", "eb", "?", "89", "?", "18", "eb", "?", "89", "?", "18", "c7" };
	fpssig = mem.FindSignature(g_GameVars.m_ModuleBase, mem.getModuleSize(), setfpsaob);

	std::vector<uint8_t> newbytes(sizeof(float));
	patch_customFPS.Initialize(fpssig + 3, newbytes);

	std::cout << "limitsig: " << limitsig << "\n";
	std::cout << "fpssig: " << fpssig << "\n";

}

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


	if (ImGui::Checkbox("CUSTOM FPS ", &g_GameVars.FPS_usedbg)) {


		patch_customFPS.Toggle(g_GameVars.FPS_usedbg);
		Patch((BYTE*)limitsig, (BYTE*)"\xC7\x45\xEF\x00\x00\x00\x00", 7);
		std::cout << ("[+] FPS LIMIT REMOVED\n");
	}
}


//if (g_GameVars.b_FPS) {
//	ImGui::SameLine();
//	ImGui::SetNextItemWidth(50);
//	ImGui::InputFloat("##", &g_GameVars.f_FPS, 0, 999);
//	ImGui::SameLine();
//	if (ImGui::Button("+"))
//		g_GameVars.f_FPS = g_GameVars.f_FPS + 1;
//	ImGui::SameLine();
//	if (ImGui::Button("-"))
//		g_GameVars.f_FPS = g_GameVars.f_FPS - 1;
//	ImGui::SameLine();
//	if (ImGui::Button("RESET"))
//		g_GameVars.f_FPS = 60;
//}
