#pragma once

#include <string>

// ── Linux-native memory I/O via process_vm_readv / process_vm_writev ──
// Replaces ReadProcessMemory / WriteProcessMemory / VirtualProtectEx.
// No page protection dance needed — process_vm_writev handles CoW transparently.
// g_target_pid comes from Global_Init (the game's Linux PID).

template<typename T>
class MEM
{
public:
    static T ReadMemory(uintptr_t address)
    {
        T buffer;
        struct iovec local  = { .iov_base = &buffer, .iov_len = sizeof(T) };
        struct iovec remote = { .iov_base = reinterpret_cast<void*>(address), .iov_len = sizeof(T) };
        ssize_t n = process_vm_readv(g_target_pid, &local, 1, &remote, 1, 0);
        if (n != static_cast<ssize_t>(sizeof(T)))
            throw std::runtime_error(
                "MEM::ReadMemory failed at 0x" + std::to_string(address));
        return buffer;
    }

    static void WriteMemory(uintptr_t address, T value)
    {
        struct iovec local  = { .iov_base = &value, .iov_len = sizeof(T) };
        struct iovec remote = { .iov_base = reinterpret_cast<void*>(address), .iov_len = sizeof(T) };
        ssize_t n = process_vm_writev(g_target_pid, &local, 1, &remote, 1, 0);
        if (n != static_cast<ssize_t>(sizeof(T)))
            throw std::runtime_error(
                "MEM::WriteMemory failed at 0x" + std::to_string(address));
    }

    // Bulk read — for arrays / structs larger than sizeof(T)
    static void ReadMemoryBlock(uintptr_t address, void *buffer, size_t size)
    {
        struct iovec local  = { .iov_base = buffer, .iov_len = size };
        struct iovec remote = { .iov_base = reinterpret_cast<void*>(address), .iov_len = size };
        ssize_t n = process_vm_readv(g_target_pid, &local, 1, &remote, 1, 0);
        if (n != static_cast<ssize_t>(size))
            throw std::runtime_error(
                "MEM::ReadMemoryBlock failed at 0x" + std::to_string(address));
    }
};
