#include "ERGame.hpp"
#include "GameData.hpp"
#include "mem_utils.hpp"
#include "tab_info.h"
#include <memory>

using namespace Tabs;


void Info::Reset() {


}


void Info::Draw() {

	ImGui::Text("FOV: %.2f", g_GameVars.fov);
	ImGui::Text("FPS max: %.1f", g_GameVars.desiredMaxFPS);
	ImGui::Separator();
	ImGui::Spacing();

	ImGui::Text("Deaths: %u", g_GameVars.deathCount);
	ImGui::Text("current hp: %u", g_GameVars.currentHP);
	ImGui::Text("max hp: %u", g_GameVars.maxHP);
	ImGui::Text("current animation ID: %u", g_GameVars.animPlayer);
	ImGui::Separator();

	ImGui::Text("player x %f: ", g_GameVars.playerGPos.x);
	ImGui::Text("player y: %f", g_GameVars.playerGPos.y);
	ImGui::Text("player z: %f", g_GameVars.playerGPos.z);

}