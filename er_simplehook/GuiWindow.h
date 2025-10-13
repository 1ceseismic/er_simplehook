#pragma once
#include "ImGui/imgui.h"
#include "Imgui/imgui_impl_dx12.h"
#include "Imgui/imgui_impl_win32.h"
#include "ImGui/imgui_internal.h"
#include "tab_entity.h"
#include "tab_info.h"
#include "tab_misc.h"
#include "tab_player.h"
#include <memory>
#include <string>
#include <Windows.h>



constexpr const char* WINDOW_NAME = "er testing hook : 1ceseismic";
constexpr const char* MODULE_NAME = nullptr;
constexpr float FONT_SIZE = 20.0f;
constexpr float WINDOW_WIDTH = 600.0f;
constexpr float WINDOW_HEIGHT = 400.0f;
constexpr ImGuiID CLOSE_BUTTON_ID = 0x1000;
constexpr ImGuiID CHILD_FRAME_ID = 0x2000;

class GuiWindow {
public:

	HWND hWnd;
	HMODULE hModule;
	HANDLE hProcess;
	std::string fontPath;
	std::string windowTitle;
	LPBYTE lpBuffer;
	LPBYTE lpModuleAddress;
	ImVec2 initialPosition;

	bool showMenu;
	bool showPlayerTab = true;
	bool showEntityTab = true;


	GuiWindow();
	~GuiWindow();

	void Initialize();
	void Update();

};

namespace ER
{
	class Menu {
	public:
		bool b_ESP = FALSE;
		bool  b_FPS = FALSE;
	};
	inline std::unique_ptr<Menu> g_Menu;
}