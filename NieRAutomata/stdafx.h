#pragma once

// ── Linux system headers ──
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <iostream>
#include <vector>
#include <stdexcept>
#include <unistd.h>
#include <sys/uio.h>
#include <dirent.h>

// ── Windows → Linux type compatibility ──
typedef uint8_t      BYTE;
typedef uint32_t     DWORD;
typedef void*        LPVOID;
typedef const void*  LPCVOID;
typedef size_t       SIZE_T;
typedef int64_t      INT64;

// ── Project headers ──
#include "GOFFSET.h"
#include "Global_Init.h"
#include "MEM.hpp"
#include "GameInside.h"
#include "HOOK.h"

// ── Game .exe name for /proc/<pid>/maps lookup ──
#define TARGET_GAME_EXE_NAME "NieRAutomata.exe"
