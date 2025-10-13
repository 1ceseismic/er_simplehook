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

	uintptr_t fpspatchaddr = fpssig + 3;
	std::vector<unsigned char> expectedBytes = { 0x89, 0x88, 0x88, 0x3c };

	std::vector<unsigned char> currentBytes(4);

	for (size_t i = 0; i < expectedBytes.size(); ++i) {
		currentBytes[i] = Read<BYTE>(fpspatchaddr + i);
	}

	if (memcmp(currentBytes.data(), expectedBytes.data(), 4) != 0) {
		std::cerr << "ERROR: FPS patch target does not match expected bytes!" << std::endl;
		std::cerr << "Found at " << std::hex << fpspatchaddr << ": ";
		for (auto b : currentBytes) { printf("%02x ", b); }
		std::cerr << "\nExpected: 89 88 88 3c" << std::endl;

		g_GameVars.FPS_custom = false;
		return;
	}
	std::cout << "FPS patch target verify success at: " << std::hex << fpspatchaddr << std::endl;


	float frametime = 1.0f / 85.0f; // (1000 / 85) / 1000
	std::vector<unsigned char> frametimeBytes(sizeof(float));
	memcpy(&frametimeBytes[0], &frametime, sizeof(float));

	patch_customFPS.Initialize(fpspatchaddr, frametimeBytes);

	//std::cout << "fpssig+3: " << fpssig + 3 << std::endl;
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
		ImGui::TableNextColumn();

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
	animSpeedCached = Read<float_t>(g_GamePtrs.pAnimSpeed);
	ImGui::SliderFloat("speed (global anim)", &animSpeedCached, 0.1f, 30.0f);
	Write(g_GamePtrs.pAnimSpeed, animSpeedCached);

	static float camFovYCached = g_GameVars.fov;
	camFovYCached = Read<float_t>(g_GamePtrs.pCamFovY);
	ImGui::SliderFloat("camfovY ", &camFovYCached, 1.0f, 200.0f);
	Write(g_GamePtrs.pCamFovY, camFovYCached);


	if (ImGui::Checkbox("CUSTOM FPS ", &g_GameVars.FPS_custom)) {

		patch_customFPS.Toggle(g_GameVars.FPS_custom);

		std::cout << "[+] FPS LIMIT TOGGLED: " << g_GameVars.FPS_custom << std::endl;
	}
}
