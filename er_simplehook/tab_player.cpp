#include "GameData.hpp"
#include "mem_utils.hpp"
#include "tab_player.h"
#include <memory>

using namespace Tabs;

void Player::Reset() {

}


void Player::Draw() {
	if (!g_GameData.pPlayerPosition) return;
	ImGuiWindow* window = GImGui->CurrentWindow;
	ImGui::Text("Character shit");
	ImGui::Separator();
	ImGui::Spacing();

	ImGui::Text("Health: %d", g_GameData.pPlayerStats->currentHP);

	ImGui::Text("Pos X: %d", g_GameData.pPlayerPosition->x);
	ImGui::Text("Pos Y: %d", g_GameData.pPlayerPosition->y);
	ImGui::Text("Pos Z: %d", g_GameData.pPlayerPosition->z);

	if (!g_GameData.pPlayerStats) {
		ImGui::Text("player stats pointer is null");
		return;
	}


	ImGui::Text("current hp: %d", g_GameData.pPlayerStats->currentHP);
}

