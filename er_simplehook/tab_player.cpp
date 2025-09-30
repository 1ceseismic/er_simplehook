#include "GuiWindow.h"
#include "tab_player.h"
#include <memory>

using namespace ER::Tabs;


void Player::Reset() {

}


void Player::Draw() {

	ImGuiWindow* window = GImGui->CurrentWindow;
	ImGui::Text("Character shit");

	ImGui::Spacing();
	ImGui::Separator();


	ImGui::Text("CHARATER ATTRIBUTES");
	ImGui::Spacing();

	//ImGui::Text("Runes:        ");
	//ImGui::SameLine();
	//ImGui::InputInt("##Runes", (int*)&g_GameDataMan->GameData->CurrentRunes);

	//ImGui::Text("Level:        ");
	//ImGui::SameLine();
	//ImGui::InputInt("##Level", (int*)&g_GameDataMan->GameData->Level);

}


