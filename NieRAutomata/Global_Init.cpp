#include "stdafx.h"

// ── Global state ──
pid_t     g_target_pid               = 0;
uintptr_t g_ModuleBase_NieRAutomata  = 0;
GameInside g_GameInside;

// ── Helper: check if a string is all digits ──
static bool is_number(const char *s) {
    if (!s || !*s) return false;
    for (; *s; s++)
        if (*s < '0' || *s > '9') return false;
    return true;
}

// ── Find a Wine process that has target .exe mapped ──
pid_t find_game_pid(const char *exe_name) {
    DIR *proc = opendir("/proc");
    if (!proc) return -1;

    struct dirent *entry;
    while ((entry = readdir(proc)) != NULL) {
        if (entry->d_type != DT_DIR) continue;
        if (!is_number(entry->d_name)) continue;

        char maps_path[256];
        snprintf(maps_path, sizeof(maps_path), "/proc/%s/maps", entry->d_name);
        FILE *f = fopen(maps_path, "r");
        if (!f) continue;

        char line[512];
        bool found = false;
        while (fgets(line, sizeof(line), f)) {
            if (strstr(line, exe_name)) {
                found = true;
                break;
            }
        }
        fclose(f);

        if (found) {
            pid_t pid = (pid_t)strtol(entry->d_name, NULL, 10);
            closedir(proc);
            return pid;
        }
    }
    closedir(proc);
    return -1;
}

// ── Parse /proc/<pid>/maps for the first mapping of target .exe ──
uintptr_t get_module_base(pid_t pid, const char *exe_name) {
    char maps_path[256];
    snprintf(maps_path, sizeof(maps_path), "/proc/%d/maps", pid);

    FILE *f = fopen(maps_path, "r");
    if (!f) return 0;

    char line[512];
    uintptr_t base = 0;
    while (fgets(line, sizeof(line), f)) {
        if (strstr(line, exe_name)) {
            // Format: "00400000-00401000 r-xp 00000000 fd:01 ... /path/to/game.exe"
            char *dash = strchr(line, '-');
            if (!dash) continue;
            *dash = '\0';
            base = strtoull(line, NULL, 16);
            break;
        }
    }
    fclose(f);
    return base;
}

// ── One-shot init: find PID → find base → init GameInside ──
void Global_Init() {
    g_target_pid = find_game_pid(TARGET_GAME_EXE_NAME);
    if (g_target_pid <= 0)
        throw std::runtime_error("Failed to find " + std::string(TARGET_GAME_EXE_NAME) + " process");

    g_ModuleBase_NieRAutomata = get_module_base(g_target_pid, TARGET_GAME_EXE_NAME);
    if (g_ModuleBase_NieRAutomata == 0) {
        g_target_pid = 0;
        throw std::runtime_error("Failed to get module base address from /proc/" +
                                 std::to_string(g_target_pid) + "/maps");
    }

    std::cout << "Global initialization completed successfully!" << std::endl;
    std::cout << "PID: " << g_target_pid << std::endl;
    std::cout << "Module Base: 0x" << std::hex << g_ModuleBase_NieRAutomata << std::dec << std::endl;

    if (!g_GameInside.Initialize(g_ModuleBase_NieRAutomata)) {
        Global_Cleanup();
        throw std::runtime_error("Failed to initialize game data");
    }
}

// ── Cleanup ──
void Global_Cleanup() {
    RestoreCodeCave();
    g_target_pid              = 0;
    g_ModuleBase_NieRAutomata = 0;
}
