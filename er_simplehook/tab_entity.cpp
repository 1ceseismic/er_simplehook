#include "GuiWindow.h"
#include "tab_entity.h"



using namespace ER::Tabs;

void Entity::Reset() {

}


void Entity::Draw() {

	ImGuiWindow* window = GImGui->CurrentWindow;
	ImGui::Text("[ENTITY]", TRUE, ImColor(0, 255, 255, 200));
	ImGui::Spacing();
	ImGui::Separator();

}