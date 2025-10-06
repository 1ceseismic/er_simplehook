#include "ERGame.hpp"
#include "GameData.hpp"
#include "logger.h"
#include "mem_utils.hpp"
#include "mem_utils.hpp"
#include "tab_player.h"
#include <memory>

using namespace Tabs;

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
		if (ImGui::Checkbox("##Gravity_Disable", &g_GameVars.plyrGravDisable)) {
			g_eldenGame->toggleFlag(g_GamePtrs.pPlayerGravDisable);
		}

		ImGui::Separator();
		ImGui::Spacing();
	}


	ImGui::Text("current hp: %u", g_GameVars.currentHP);
	ImGui::Text("max hp: %u", g_GameVars.maxHP);
	ImGui::Separator();

	ImGui::Text("player x %f: ", g_GameVars.playerGPos.x);
	ImGui::Text("player y: %f", g_GameVars.playerGPos.y);
	ImGui::Text("player z: %f", g_GameVars.playerGPos.z);



}

void Player::DrawTP() {
	float newX = 0;
	float newY = 0;
	float newZ = 0;

	//ImGui::Text("PosX:    ");
	//ImGui::SameLine();
	//ImGui::InputFloat("##PosX", &newX, 1.0f, 10.0f);

	//ImGui::Text("PosY:    ");
	//ImGui::SameLine();
	//ImGui::InputFloat("##PosY", &newY, 1.0f, 10.0f);

	//ImGui::Text("PosZ:    ");
	//ImGui::SameLine();
	//ImGui::InputFloat("##PosZ", &newZ, 1.0f, 10.0f);

	//if (ImGui::Button("teleport to new coords")) {
	//	g_eldenGame->TPTO(Vector3{ newX, newY, newZ });
	//}

	if (ImGui::Button("save current tp pos")) {
		g_GameVars.saved_tps.push_back(g_GameVars.playerGPos);
		printf("saved current pos (x: %f, y: %f, z: %f) to saved_tps \n", g_GameVars.playerGPos.x, g_GameVars.playerGPos.y, g_GameVars.playerGPos.z);
	}

	if (ImGui::CollapsingHeader("tp to saved positions")) {

		for (Vector3& pos : g_GameVars.saved_tps) {

			if (ImGui::Button(pos.toString().c_str())) {
				g_eldenGame->TPTO(pos);
			}
		}
	}
}

