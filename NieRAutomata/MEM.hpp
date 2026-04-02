#pragma once

template<typename T>
class MEM
{
public:
    static T ReadMemory(uintptr_t address)
    {
        T buffer;
        SIZE_T bytesRead;
        if (ReadProcessMemory(hProcess, reinterpret_cast<LPCVOID>(address), &buffer, sizeof(T), &bytesRead) && bytesRead == sizeof(T))
        {
            return buffer;
        }
        throw std::runtime_error("Failed to read memory");
    }

    static void WriteMemory(uintptr_t address, T value)
    {
        SIZE_T bytesWritten;
        DWORD oldProtect;
        DWORD  _Protect_;
		VirtualProtectEx(hProcess, reinterpret_cast<LPVOID>(address), sizeof(T), PAGE_EXECUTE_READWRITE, &oldProtect);
        if (!WriteProcessMemory(hProcess, reinterpret_cast<LPVOID>(address), &value, sizeof(T), &bytesWritten) || bytesWritten != sizeof(T))
        {
            VirtualProtectEx(hProcess, reinterpret_cast<LPVOID>(address), sizeof(T), oldProtect, &_Protect_);
            throw std::runtime_error("Failed to write memory");
        }
        VirtualProtectEx(hProcess, reinterpret_cast<LPVOID>(address), sizeof(T), oldProtect, &_Protect_);
    }
};
