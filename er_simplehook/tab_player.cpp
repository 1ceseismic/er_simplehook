#include "ERGame.hpp"
#include "GameData.hpp"
#include "mem_utils.hpp"
#include "tab_player.h"
#include <memory>

using namespace Tabs;
Offsets& ofs = g_GameVars.offsets;
GamePointers& ptrs = g_GamePtrs;
GameVariables& gv = g_GameVars;

struct FlagInfo {
	const char* label;
	bool* state_variable;
	uintptr_t* game_pointer;
};

std::vector<FlagInfo>& getFlags() {
	static std::vector<FlagInfo> flags = {
		{ "Invincibility", &gv.Invincible, &ptrs.pNoDead },
		{ "No damage", &gv.playerNoDmg, &ptrs.pPlayerNoDmg},
		{ "One punch man", &gv.oneHitKill, &ptrs.pOnePunchMan},
		{ "Unlimited Stamina",&gv.UnlimStamina, &ptrs.pUnlimStamina },
		{ "Unlimited FP", &gv.UnlimFP, &ptrs.pUnlimFP },
		{ "Disable Gravity", &gv.plyrGravDisable, &ptrs.pPlayerGravDisable },
		{ "Unlimited Consumables", &gv.unlimConsumables, &ptrs.pUnlimConsumables },
		{ "Invisible to AI", &gv.Invisibility, &ptrs.pInvis },
		{ "Force parry success", &gv.ForceParry, &ptrs.pForceParry },
		{ "Invincible Torrent", &gv.InvincibleHorse, &ptrs.pNoDeadHorse }
	};
	return flags;
}

void CreateFlagCheckbox(const char* label, bool* v, uintptr_t* flagPtr) {
	if (ImGui::Checkbox(label, v)) {
		toggleValue(flagPtr);
	}
}


void Player::Reset() {

}


void Player::Draw() {
	ImGui::Text("Character shit");
	ImGui::Separator();
	ImGui::Spacing();

	if (ImGui::CollapsingHeader("Flags")) {
		int columns = 3;

		if (ImGui::BeginTable("flags_grid", columns)) {

			for (auto& flag : getFlags()) {
				ImGui::TableNextColumn();
				CreateFlagCheckbox(flag.label, flag.state_variable, flag.game_pointer);
			}
			ImGui::EndTable();
		}
		ImGui::Separator();
		ImGui::Spacing();
	}

	ImGui::Text("Deaths: %u", gv.deathCount);
	ImGui::Text("current hp: %u", gv.currentHP);
	ImGui::Text("max hp: %u", gv.maxHP);
	ImGui::Text("current animation ID: %u", gv.animPlayer);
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

