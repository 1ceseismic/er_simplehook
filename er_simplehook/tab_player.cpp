#include "ERGame.hpp"
#include "GameData.hpp"
#include "logger.h"
#include "mem_utils.hpp"
#include "mem_utils.hpp"
#include "tab_player.h"
#include <memory>

using namespace Tabs;
Offsets& ofs = g_GameVars.offsets;
GamePointers& ptrs = g_GamePtrs;
GameVariables& gv = g_GameVars;

void Player::Reset() {

}


void Player::Draw() {
	//LOG_INFO("drawing player tab");
	//if (!g_GameData.pPlayerPosition) return;
	ImGuiWindow* window = GImGui->CurrentWindow;
	ImGui::Text("Character shit");
	ImGui::Separator();
	ImGui::Spacing();

	if (ImGui::CollapsingHeader("flags")) {
		ImGui::Text("Disable gravity?: ");
		ImGui::SameLine();
		if (ImGui::Checkbox("##Gravity_Disable", &gv.plyrGravDisable)) {
			g_eldenGame->toggleFlag(ptrs.pPlayerGravDisable);
		}

		ImGui::Text("Unlimited consumables");
		ImGui::SameLine();
		if (ImGui::Checkbox("##Unlim_Consumables", &gv.unlimConsumables)) {

			g_eldenGame->toggleFlag(ptrs.pUnlimConsumables);
		}


		ImGui::Separator();
		ImGui::Spacing();
	}


	ImGui::Text("current hp: %u", gv.currentHP);
	ImGui::Text("max hp: %u", gv.maxHP);
	ImGui::Separator();

	ImGui::Text("player x %f: ", gv.playerGPos.x);
	ImGui::Text("player y: %f", gv.playerGPos.y);
	ImGui::Text("player z: %f", gv.playerGPos.z);



}

void Player::DrawTP() {
	float newX = 0;
	float newY = 0;
	float newZ = 0;

	ImGui::SliderInt(std::string("TP wait time *ms*").c_str(), &g_eldenGame->tp_wait_time_ms, 10, 30000);

	if (ImGui::Button("save current tp pos")) {
		gv.saved_tps.push_back(gv.playerGPos);
		printf("saved current pos (x: %f, y: %f, z: %f) to saved_tps \n", gv.playerGPos.x, gv.playerGPos.y, gv.playerGPos.z);
	}

	if (ImGui::CollapsingHeader("tp to saved positions")) {

		for (Vector3& pos : gv.saved_tps) {

			if (ImGui::Button(pos.toString().c_str())) {
				g_eldenGame->TPTO(pos);
			}
		}
	}
}

