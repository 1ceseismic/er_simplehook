#include "ERGame.hpp"
#include "GameData.hpp"
#include "GuiWindow.h"
#include "mem_utils.hpp"

GuiWindow::GuiWindow() {
	this->hWnd = nullptr;
	this->hModule = nullptr;
	this->hProcess = nullptr;
	this->lpModuleAddress = nullptr;
	this->initialPosition = ImVec2(0.0f, 0.0f);
	this->showMenu = true;

	LPSTR lpBuffer = new char[MAX_PATH] {};
	::GetEnvironmentVariable("WINDIR", lpBuffer, MAX_PATH);
	::strcat_s(lpBuffer, MAX_PATH, "\\Fonts\\segoeui.ttf");
	this->fontPath = lpBuffer;
	delete[] lpBuffer;

	this->windowTitle = this->windowTitle.append(WINDOW_NAME);

	// Allocate memory
	this->lpBuffer = (LPBYTE)::VirtualAlloc(NULL, 0x1000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
	if (this->lpBuffer)
		::memset(this->lpBuffer, 0xCC, 0x1000);
}

GuiWindow::~GuiWindow() {
	::VirtualFree(this->lpBuffer, 0, MEM_RELEASE);
}

static bool CALLBACK EnumHwndCallback(HWND hWnd, LPARAM lParam) {
	const auto isMainWindow = [hWnd]() {
		return GetWindow(hWnd, GW_OWNER) == nullptr && IsWindowVisible(hWnd);
	};

	DWORD dwProcessId = 0;
	GetWindowThreadProcessId(hWnd, &dwProcessId);

	if (GetCurrentProcessId() != dwProcessId || !isMainWindow() || hWnd == GetConsoleWindow())
		return true;

	*(HWND*)lParam = hWnd;

	return false;
}

void GuiWindow::Initialize() {
	do {
		::EnumWindows((WNDENUMPROC)EnumHwndCallback, (LPARAM)&this->hWnd);
		Sleep(200);
	} while (!this->hWnd);

	this->hProcess = ::GetCurrentProcess();
	this->hModule = ::GetModuleHandle(MODULE_NAME);
	this->lpModuleAddress = (LPBYTE)this->hModule;

	MemManager::Get().Attach(hModule);
	ER::g_Menu = std::make_unique<ER::Menu>();
	g_eldenGame = std::make_unique<ER::ERGame>();
	g_eldenGame->Init();
}

void GuiWindow::Update() {

	const ImGuiWindowFlags windowflags =
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoScrollbar |
		ImGuiWindowFlags_NoSavedSettings;
	ImGui::Begin(WINDOW_NAME, nullptr, windowflags);

	ImVec2& windowPadding = ImGui::GetStyle().WindowPadding;
	ImVec2 windowPosition = ImGui::GetWindowPos();

	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
	if (ImGui::CloseButton(CLOSE_BUTTON_ID, ImVec2(windowPosition.x + WINDOW_WIDTH - FONT_SIZE, windowPosition.y)))
		ImGui::PopStyleVar();
	ImGui::PopStyleVar();

	const std::string hotKey = std::string("Press DELETE to toggle menu");
	ImVec2 textSize = ImGui::CalcTextSize(hotKey.c_str());
	ImGui::SetCursorPos(ImVec2(WINDOW_WIDTH - windowPadding.x - textSize.x, WINDOW_HEIGHT - windowPadding.y - textSize.y));
	ImGui::Text(hotKey.c_str());


	ImGui::SetCursorPos(ImVec2(windowPadding.x, windowPadding.y));
	ImGui::Text(windowTitle.c_str());


	g_eldenGame->Update();

	ImGui::Checkbox("show player tab", &showPlayerTab);
	ImGui::Checkbox("show entity tab", &showEntityTab);

	if (ImGui::BeginTabBar("##tabs", ImGuiTabBarFlags_None)) {

		if (showPlayerTab && ImGui::BeginTabItem("PLAYER")) {
			Tabs::Player::Draw();
			ImGui::EndTabItem();

		}
		if (showEntityTab && ImGui::BeginTabItem("ENTITIES")) {
			Tabs::Entity::Draw();
			ImGui::EndTabItem();

		}
		if (ImGui::BeginTabItem("locations")) {
			Tabs::Player::DrawTP();
			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Misc")) {
			Tabs::Misc::Draw();
			ImGui::EndTabItem();
		}

		ImGui::EndTabBar();
	}

	static bool bInitialized = false;
	static bool bIsPatched = false;
	static std::vector<BYTE> originalRuneLossBytes(5);
	static uintptr_t runeLossPatchAddress = 0;
	if (!bInitialized) {
		// You've already confirmed your offset is correct.
		uintptr_t baseAddress = g_GameVars.m_ModuleBase + g_GameVars.offsets.ptr_RUNE_LOSS;

		// Check if the address and code signature look valid before proceeding.
		// The first byte of the instruction to be patched is E8 (a CALL instruction).
		if (baseAddress != 0) {
			runeLossPatchAddress = baseAddress + 3;

			// Read and securely store the original bytes ONE TIME.
			for (unsigned int i = 0; i < 5; ++i) {
				originalRuneLossBytes[i] = Read<BYTE>(runeLossPatchAddress + i);
				std::cout << "original bytes for i=" << i << " => " << std::hex << originalRuneLossBytes[i] << "\n";

			}

			// Mark as successfully initialized.
			bInitialized = true;
		}
	}
	if (bInitialized) {
		// The ImGui checkbox now only changes the desired state.
		ImGui::Checkbox("Disable Rune Loss", &g_GameVars.RuneLossDisabled);

		// If we WANT the patch but it's NOT applied yet...
		if (g_GameVars.RuneLossDisabled && !bIsPatched) {
			Nop((BYTE*)runeLossPatchAddress, 5);
			bIsPatched = true;
		}
		// If we DON'T WANT the patch but it IS applied...
		else if (!g_GameVars.RuneLossDisabled && bIsPatched) {
			// Use the safely stored original bytes from initialization.
			Patch((BYTE*)runeLossPatchAddress, originalRuneLossBytes.data(), 5);
			bIsPatched = false;
		}
	} else {
		// If initialization failed, show a disabled checkbox to the user.
		ImGui::TextColored(ImVec4(1.0f, 0.4f, 0.4f, 1.0f), "Disable Rune Loss (Initialization Failed)");
	}

	ImGui::End();

}
