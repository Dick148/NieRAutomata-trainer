#pragma once

#include <sys/types.h>

// ── Forward declarations ──
pid_t      find_game_pid(const char *exe_name);
uintptr_t  get_module_base(pid_t pid, const char *exe_name);
void       Global_Init();
void       Global_Cleanup();

// ── Global state (was HANDLE / DWORD / HMODULE on Windows) ──
extern pid_t      g_target_pid;               // Linux PID of the Wine game process
extern uintptr_t  g_ModuleBase_NieRAutomata;  // base address from /proc/<pid>/maps
extern class GameInside g_GameInside;
