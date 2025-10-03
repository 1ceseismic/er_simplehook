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

	ImGui::Text("current hp: %u", g_GameData.currentHP);
	ImGui::Text("max hp: %u", g_GameData.maxHP);

	//ImGui::Text("Pos X: %d", g_GameData.pPlayerPosition->x);
	//ImGui::Text("Pos Y: %d", g_GameData.pPlayerPosition->y);
	//ImGui::Text("Pos Z: %d", g_GameData.pPlayerPosition->z);

	//if (!g_GameData.pPlayerStats) {
	//	ImGui::Text("player stats pointer is null");
	//	return;
	//}


}

