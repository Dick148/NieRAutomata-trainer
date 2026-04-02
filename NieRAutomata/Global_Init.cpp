#include "stdafx.h"

// 定义全局变量
HANDLE hProcess = nullptr;
DWORD pid = 0;
HMODULE hModule_NieRAutomata = nullptr;
GameInside g_GameInside;

DWORD GetPIDByName()
{
    DWORD dwpid = 0;
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot != INVALID_HANDLE_VALUE)
    {
        PROCESSENTRY32 pe;
        pe.dwSize = sizeof(PROCESSENTRY32);
        if (Process32First(hSnapshot, &pe))
        {
            do
            {
                if (wcscmp(pe.szExeFile, TARGET_GAME_PROCESS_NAME) == 0)
                {
                    dwpid = pe.th32ProcessID;
                    break;
                }
            } while (Process32Next(hSnapshot, &pe));
        }
        CloseHandle(hSnapshot);
    }
    return dwpid;
}

HMODULE GetModuleBaseAddress(DWORD dwpid, const wchar_t* moduleName)
{
    HMODULE hModule = NULL;
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, dwpid);
    if (hSnapshot != INVALID_HANDLE_VALUE)
    {
        MODULEENTRY32 me;
        me.dwSize = sizeof(MODULEENTRY32);
        if (Module32First(hSnapshot, &me))
        {
            do
            {
                if (wcscmp(me.szModule, moduleName) == 0)
                {
                    hModule = me.hModule;
                    break;
                }
            } while (Module32Next(hSnapshot, &me));
        }
        CloseHandle(hSnapshot);
    }
    return hModule;
}

HANDLE GetProcessHandle(DWORD pid)
{
    return OpenProcess(PROCESS_ALL_ACCESS, FALSE, pid);
}

void Global_Init()
{
    pid = GetPIDByName();
    if (pid == 0)
    {
        throw std::runtime_error("Failed to find NieRAutomata process");
    }

    hProcess = GetProcessHandle(pid);
    if (hProcess == nullptr)
    {
        throw std::runtime_error("Failed to open process handle");
    }

    hModule_NieRAutomata = GetModuleBaseAddress(pid, TARGET_GAME_PROCESS_NAME);
    if (hModule_NieRAutomata == nullptr)
    {
        CloseHandle(hProcess);
        hProcess = nullptr;
        throw std::runtime_error("Failed to get module base address");
    }

    std::cout << "Global initialization completed successfully!" << std::endl;
    std::cout << "PID: " << pid << std::endl;
    std::cout << "Module Base: 0x" << std::hex << hModule_NieRAutomata << std::dec << std::endl;

    // 初始化游戏内部数据
    if (!g_GameInside.Initialize(reinterpret_cast<uintptr_t>(hModule_NieRAutomata)))
    {
        Global_Cleanup();
        throw std::runtime_error("Failed to initialize game data");
    }

}

void Global_Cleanup()
{
    RestoreCodeCave();
    if (hProcess != nullptr)
    {
        CloseHandle(hProcess);
        hProcess = nullptr;
    }
    pid = 0;
    hModule_NieRAutomata = nullptr;
}
