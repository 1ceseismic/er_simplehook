#include "GuiWindow.h"
#include "tab_entity.h"



using namespace Tabs;

void Entity::Reset() {

}


void Entity::Draw() {

	ImGuiWindow* window = GImGui->CurrentWindow;
	ImGui::Text("Entity shit");
	ImGui::Separator();
	ImGui::Spacing();
}