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

	ImGui::Text("current hp: %u", g_GameVars.currentHP);
	ImGui::Text("max hp: %u", g_GameVars.maxHP);
	ImGui::Text("player x %f: ", g_GameVars.playerX);
	ImGui::Text("player y: %f", g_GameVars.playerY);
	ImGui::Text("player z: %f", g_GameVars.playerZ);

	//ImGui::Text("max hp via pChrData: %u", g_GameData.pCharData->Health);

	/*ImGui::Text("Pos X: %d", g_GameData.pCharPhysics->Position.x);
	ImGui::Text("Pos Y: %d", g_GameData.pCharPhysics->Position.y);
	ImGui::Text("Pos Z: %d", g_GameData.pCharPhysics->Position.z);*/


}

