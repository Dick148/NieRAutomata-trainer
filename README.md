# NieRAutomata-trainer (Linux/Wine port)

A C++ trainer for NieR: Automata (尼尔：机械纪元), ported from Windows to Linux/Wine.

Uses Linux-native process memory I/O (`process_vm_readv` / `process_vm_writev`)
instead of the Windows `ReadProcessMemory` / `WriteProcessMemory` API.

## How it works

```
/proc traversal   →  find Wine PID with game .exe mapped
/proc/<pid>/maps  →  get module base address
process_vm_readv  →  read game memory (items, chips, player stats)
process_vm_writev →  write cheats (invincible, no cooldown, etc.)
```

## Build

```bash
make
```

Requires g++ and GNU Make. No external libraries beyond libc/libstdc++.

## Run

```bash
./NieRAutomata_trainer
```

The game must be running under Wine first. The trainer auto-discovers the
process by scanning `/proc` for any process that has `NieRAutomata.exe` mapped.

## Features

- Invincible mode
- No skill cooldown
- Infinite jump
- Custom speed rate
- Custom damage rate
- Weapon/Pod upgrade no cost
- Chip cost minimum
- Manual fishing (select any fish)
- Item list browser
- Chip attribute editor
- Player attribute editor

## Platform

| Component | Original (main branch) | This branch (linux-port) |
|-----------|----------------------|--------------------------|
| OS | Windows | Linux (Wine) |
| Build | Visual Studio 2022 (.sln) | GNU Make + g++ |
| Memory I/O | ReadProcessMemory / WriteProcessMemory | process_vm_readv / process_vm_writev |
| Process discovery | CreateToolhelp32Snapshot | /proc traversal |
| Module base | MODULEENTRY32 | /proc/<pid>/maps |

## Author

[Dick148](https://github.com/Dick148)
