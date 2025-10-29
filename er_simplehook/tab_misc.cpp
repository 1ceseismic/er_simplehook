#include "ERGame.hpp"
#include "GameData.hpp"
#include "mem_utils.hpp"
#include "tab_misc.h"
#include <cmath>
#include <memory>
using namespace Tabs;


void Misc::Reset() {
	std::cout << "Reset() /init misc tab" << std::endl;

	uintptr_t fpspatchaddr = g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_SET_FPS;
	std::vector<unsigned char> expectedBytes = { 0x89, 0x88, 0x88, 0x3c };
	std::vector<unsigned char> currentBytes(4);
	ReadBytes(fpspatchaddr, currentBytes.data(), expectedBytes.size());

	if (memcmp(currentBytes.data(), expectedBytes.data(), 4 == 0)) {
		std::cout << "FPS patch target is in original state. Initializing for first time" << std::endl;
		float default_ft = 1.0f / g_GameVars.desiredMaxFPS;

		std::vector<unsigned char> patchedBytes(sizeof(float));
		memcpy(&patchedBytes[0], &default_ft, sizeof(float));
		patch_customFPS.Initialize(fpspatchaddr, patchedBytes);
		g_GameVars.FPS_custom = false;

	} else {
		std::cout << "FPS patch target appears to be already patched. Re-initializing..." << std::endl;
		patch_customFPS.Initialize(fpspatchaddr, expectedBytes);
		float curFPS;
		memcpy(&curFPS, currentBytes.data(), sizeof(float));

		g_GameVars.desiredMaxFPS = pow(curFPS, -1);
		patch_customFPS.UpdatePatchBytes(curFPS);
		g_GameVars.FPS_custom = true;
	}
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
			patch_runeLoss.Toggle(g_GameVars.RuneLossDisabled);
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


	static float animSpeedCached = Read<float_t>(g_GamePtrs.pAnimSpeed);
	ImGui::SliderFloat("speed (global anim)", &animSpeedCached, 0.1f, 30.0f);
	Write(g_GamePtrs.pAnimSpeed, animSpeedCached);


	static float camFovYCached = Read<float_t>(g_GamePtrs.pCamFovY);
	ImGui::SliderFloat("camfovY ", &camFovYCached, 1.0f, 200.0f);
	Write(g_GamePtrs.pCamFovY, camFovYCached);


	if (ImGui::Checkbox("CUSTOM FPS ", &g_GameVars.FPS_custom)) {
		patch_customFPS.Toggle(g_GameVars.FPS_custom);
		std::cout << "[+] FPS LIMIT CHANGED: " << g_GameVars.FPS_custom << std::endl;
	}

	if (g_GameVars.FPS_custom) {
		static float fpsMaxCached = g_GameVars.desiredMaxFPS;
		ImGui::InputFloat("FPS max", &fpsMaxCached, 5, 1000);
		if (fpsMaxCached != g_GameVars.desiredMaxFPS) {
			fpsMaxCached = std::round(fpsMaxCached);

			patch_customFPS.UpdatePatchBytes(1 / fpsMaxCached);
			g_GameVars.desiredMaxFPS = fpsMaxCached;
		}
	}



}

