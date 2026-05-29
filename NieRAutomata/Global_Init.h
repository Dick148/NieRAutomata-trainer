#pragma once

// 前向声明
DWORD GetPIDByName();
HMODULE GetModuleBaseAddress(DWORD pid, const wchar_t* moduleName);
HANDLE GetProcessHandle(DWORD pid);
void Global_Init();
void Global_Cleanup();

// 外部变量声明
extern HANDLE hProcess;
extern DWORD pid;
extern HMODULE hModule_NieRAutomata;
extern class GameInside g_GameInside;
