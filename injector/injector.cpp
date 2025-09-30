#include <stdbool.h>
#include <stdio.h>
#include <Windows.h>

#include <shellapi.h>
#include <TlHelp32.h>

DWORD get_process_by_name(const wchar_t* process_name) {
	PROCESSENTRY32W proc_entry = { .dwSize = sizeof(PROCESSENTRY32W) };

	HANDLE proc_list = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (proc_list == INVALID_HANDLE_VALUE)
		return -1;

	if (!Process32FirstW(proc_list, &proc_entry))
		return -1;

	do {
		if (lstrcmpiW(proc_entry.szExeFile, process_name) == 0)
			return proc_entry.th32ProcessID;
	} while (Process32NextW(proc_list, &proc_entry));

	return -1;
}

static void print_last_error(const wchar_t* prefix) {
	DWORD err = GetLastError();
	if (err == 0) {
		wprintf(L"%s: (no error)\n", prefix);
		return;
	}
	wchar_t* msg = NULL;
	FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
				   NULL, err, 0, (LPWSTR)&msg, 0, NULL);
	if (msg) {
		wprintf(L"%s: %s\n", prefix, msg);
		LocalFree(msg);
	} else {
		wprintf(L"%s: error code %u\n", prefix, err);
	}
}

// Find base address of a module (by name) in a remote process using Toolhelp snapshot
static HMODULE get_remote_module_base(DWORD pid, const wchar_t* module_name) {
	MODULEENTRY32W me = { .dwSize = sizeof(MODULEENTRY32W) };
	HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
	if (snap == INVALID_HANDLE_VALUE)
		return NULL;
	if (Module32FirstW(snap, &me)) {
		do {
			if (lstrcmpiW(me.szModule, module_name) == 0 || lstrcmpiW(me.szExePath, module_name) == 0) {
				CloseHandle(snap);
				return (HMODULE)me.modBaseAddr;
			}
		} while (Module32NextW(snap, &me));
	}
	CloseHandle(snap);
	return NULL;
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nShowCmd) {
	(void)hInstance;
	(void)hPrevInstance;
	(void)nShowCmd;
	wchar_t full_dll_path[MAX_PATH];
	const wchar_t* default_dll = L"er_simplehook.dll";
	const wchar_t* default_process = L"eldenring.exe";
	// Parse command line arguments (support: injector.exe <dll-path> [process-name])
	int argc = 0;
	LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
	const wchar_t* dll_name = default_dll;
	const wchar_t* process_name = default_process;
	bool verbose = false;
	bool force_console = false;
	if (argv) {
		// show help if requested
		if (argc >= 2 && (lstrcmpW(argv[1], L"-h") == 0 || lstrcmpW(argv[1], L"--help") == 0)) {
			wprintf(L"Usage: %ls [dll-path] [process-name] [--console] [-v|--verbose]\n", argv[0]);
			wprintf(L"Defaults: dll-path=%ls process-name=%ls\n", default_dll, default_process);
			LocalFree(argv);
			return 0;
		}

		// scan args for flags; first non-flag arg is dll, second non-flag arg is process
		int nonflag = 0;
		for (int i = 1; i < argc; ++i) {
			if (lstrcmpW(argv[i], L"-v") == 0 || lstrcmpW(argv[i], L"--verbose") == 0) {
				verbose = true;
				continue;
			}
			if (lstrcmpW(argv[i], L"--console") == 0) {
				force_console = true;
				continue;
			}
			if (argv[i][0] == L'-') continue; // unknown flag, ignore here

			if (nonflag == 0) {
				dll_name = argv[i];
				nonflag++;
			} else if (nonflag == 1) {
				process_name = argv[i];
				nonflag++;
			}
		}

		if (verbose) {
			wprintf(L"Command line: ");
			for (int i = 0; i < argc; ++i) wprintf(L"%ls ", argv[i]);
			wprintf(L"\n");
			wprintf(L"Parsed: dll=%ls process=%ls verbose=%d console=%d\n", dll_name, process_name, verbose, force_console);
		}
	}

#ifndef NDEBUG
	force_console = true;
#endif
	if (force_console) {
		AllocConsole();
		freopen("CONIN$", "r", stdin);
		freopen("CONOUT$", "w", stdout);
		freopen("CONOUT$", "w", stderr);
	}

	// (console allocation moved below after parsing args so --console flag can control it)

	DWORD process_id = get_process_by_name(process_name);
	if (process_id == (DWORD)-1) {
		wprintf(L"Failed to find process '%ls'.\n", process_name);
		if (argv) LocalFree(argv);
		return -1;
	}

	wprintf(L"[DLL Injector]\n");
	wprintf(L"Process : %ls\n", process_name);
	wprintf(L"Process ID : %i\n\n", (int)process_id);

	DWORD full_path_result = GetFullPathNameW(dll_name, MAX_PATH, full_dll_path, NULL);
	if (full_path_result == 0) {
		print_last_error(L"GetFullPathNameW failed");
		if (argv) LocalFree(argv);
		return -1;
	}
	wprintf(L"DLL to inject: %ls\n", full_dll_path);

	//validate dll exists
	DWORD fa = GetFileAttributesW(full_dll_path);
	if (fa == INVALID_FILE_ATTRIBUTES || (fa & FILE_ATTRIBUTE_DIRECTORY)) {
		wprintf(L"DLL file not found or invalid: %ls\n", full_dll_path);
		if (argv) LocalFree(argv);
		return -1;
	}
	// Open target process with the rights we need (avoid PROCESS_ALL_ACCESS when possible)
	HANDLE target_process = OpenProcess(PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION | PROCESS_VM_OPERATION | PROCESS_VM_WRITE | PROCESS_VM_READ, FALSE, process_id);
	if (target_process == NULL) {
		print_last_error(L"OpenProcess failed");
		return -1;
	}

	wprintf(L"[PROCESS INJECTION]\n");
	wprintf(L"Process opened successfully.\n");

	size_t path_len = (wcslen(full_dll_path) + 1) * sizeof(wchar_t);
	LPVOID path_address = VirtualAllocEx(target_process,
										 NULL,
										 path_len,
										 MEM_COMMIT | MEM_RESERVE,
										 PAGE_READWRITE);
	if (path_address == NULL) {
		print_last_error(L"VirtualAllocEx failed");
		if (argv) LocalFree(argv);
		return -1;
	}

	wprintf(L"Memory allocate at 0x%X\n", (UINT)(uintptr_t)path_address);

	BOOL write_result = WriteProcessMemory(target_process,
										   path_address,
										   full_dll_path,
										   (SIZE_T)path_len,
										   NULL);
	if (!write_result) {
		print_last_error(L"WriteProcessMemory failed");
		if (argv) LocalFree(argv);
		return -1;
	}

	wprintf(L"DLL path written successfully.\n");

	// Check process bitness to avoid mixing 32/64-bit injector with target
	BOOL injectorWow64 = FALSE, targetWow64 = FALSE;
	if (!IsWow64Process(GetCurrentProcess(), &injectorWow64)) injectorWow64 = FALSE;
	if (!IsWow64Process(target_process, &targetWow64)) targetWow64 = FALSE;
	if (injectorWow64 != targetWow64) {
		wprintf(L"Injector/target bitness mismatch. Compile/Run the injector with the same architecture as the target process.\n");
		CloseHandle(target_process);
		if (argv) LocalFree(argv);
		return -1;
	}

	// To avoid relying on address-space layout being identical, compute remote LoadLibraryW by
	// locating kernel32 base in the remote process and applying the offset of LoadLibraryW from local kernel32.
	HMODULE localKernel32 = GetModuleHandleW(L"kernel32.dll");
	if (!localKernel32) {
		print_last_error(L"GetModuleHandleW(kernel32) failed");
		CloseHandle(target_process);
		return -1;
	}
	FARPROC localLoadLibrary = GetProcAddress(localKernel32, "LoadLibraryW");
	if (!localLoadLibrary) {
		print_last_error(L"GetProcAddress(LoadLibraryW) failed");
		CloseHandle(target_process);
		return -1;
	}

	HMODULE remoteKernel32 = get_remote_module_base(process_id, L"kernel32.dll");
	if (!remoteKernel32) {
		print_last_error(L"Could not find kernel32.dll base in remote process");
		CloseHandle(target_process);
		if (argv) LocalFree(argv);
		return -1;
	}

	uintptr_t offset = (uintptr_t)localLoadLibrary - (uintptr_t)localKernel32;
	LPTHREAD_START_ROUTINE remoteLoadLibrary = (LPTHREAD_START_ROUTINE)((uintptr_t)remoteKernel32 + offset);
	if (verbose) {
		wprintf(L"Local kernel32 base: %p\n", localKernel32);
		wprintf(L"Local LoadLibraryW: %p\n", localLoadLibrary);
		wprintf(L"Remote kernel32 base: %p\n", remoteKernel32);
		wprintf(L"Computed remote LoadLibraryW: %p (offset 0x%p)\n", remoteLoadLibrary, (void*)offset);
	} else {
		wprintf(L"Using LoadLibraryW at remote address %p\n", remoteLoadLibrary);
	}

	HANDLE thread_creation_result = CreateRemoteThread(target_process, NULL, 0, remoteLoadLibrary, path_address, 0, NULL);
	if (!thread_creation_result) {
		print_last_error(L"CreateRemoteThread failed");
		CloseHandle(target_process);
		if (argv) LocalFree(argv);
		return -1;
	}

	WaitForSingleObject(thread_creation_result, INFINITE);
	DWORD thread_exit_code = 0;
	GetExitCodeThread(thread_creation_result, &thread_exit_code);
	CloseHandle(thread_creation_result);
	VirtualFreeEx(target_process, path_address, 0, MEM_RELEASE);

	if (thread_exit_code == 0) {
		wprintf(L"Remote LoadLibraryW returned NULL (injection failed). Thread exit code: 0x%08X\n", thread_exit_code);
	} else {
		wprintf(L"Remote LoadLibraryW returned HMODULE 0x%p (injection likely succeeded). Thread exit code: 0x%08X\n", (LPVOID)(uintptr_t)thread_exit_code, thread_exit_code);
	}

	CloseHandle(target_process);
	if (argv) LocalFree(argv);

	return 0;
}
