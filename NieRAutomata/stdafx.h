#pragma once

// Windows 系统头文件
#include <Windows.h>
#include <iostream>
#include <vector>
#include <TlHelp32.h>
#include <stdexcept>

// 项目头文件
#include "GOFFSET.h"
#include "Global_Init.h"
#include "MEM.hpp"
#include "GameInside.h"
#include "HOOK.h"

// 全局定义
#define TARGET_GAME_PROCESS_NAME L"NieRAutomata.exe"