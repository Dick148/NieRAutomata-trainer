#include "HOOK.h"

void AnyWriteMemory(uintptr_t AimAddress, LPVOID Buffer, DWORD size)
{
	SIZE_T bytesWritten;
	DWORD oldProtect;
	DWORD _protect_;
	VirtualProtectEx(hProcess, reinterpret_cast<LPVOID>(AimAddress), size, PAGE_EXECUTE_READWRITE, &oldProtect);
	if (!WriteProcessMemory(hProcess, reinterpret_cast<LPVOID>(AimAddress), Buffer, size, &bytesWritten) || bytesWritten != size)
	{
		VirtualProtectEx(hProcess, reinterpret_cast<LPVOID>(AimAddress), size, oldProtect, &_protect_);
		throw std::runtime_error("Failed to write memory");
	}
	VirtualProtectEx(hProcess, reinterpret_cast<LPVOID>(AimAddress), size, oldProtect, &_protect_);
}

//关于无敌
bool IsInvincible = false;
void EnableInvincible(bool& IsInvincible)
{
	if (IsInvincible == true)
	{
		std::cout << "Invincible is ON Now!" << std::endl;
	}
	else
	{
		//开启无敌
		MEM<BYTE>::WriteMemory((uintptr_t)hModule_NieRAutomata + IS_INVINCIBLE_FLAG, Invincible_the_Latter);
		std::cout << "Invincible Enabled!" << std::endl;
		
		//设置开关
		IsInvincible = true;
	}
}
void DisableInvincible(bool& IsInvincible)
{
	if (IsInvincible == false)
	{
		std::cout << "Invincible is OFF NOW!" << std::endl;
	}
	else
	{
		//关闭无敌
		MEM<BYTE>::WriteMemory((uintptr_t)hModule_NieRAutomata + IS_INVINCIBLE_FLAG, Invincible_the_Former);
		std::cout << "Invincible Disabled!" << std::endl;
		
		//设置开关
		IsInvincible = false;
	}
}

//关于技能0CD
bool HasNoSkillCD = false;
void EnableNoSkillCD(bool& HasNoSkillCD)
{
	if (HasNoSkillCD == true)
	{
		std::cout << "NoSkillCD is ON NOW!" << std::endl;
	}
	else
	{
		//开启0CD
		MEM<BYTE>::WriteMemory((uintptr_t)hModule_NieRAutomata + SKILL_COOL_DOWN_HOOK_ADDR, SkillCD_the_Latter);
		std::cout << "No SkillCD Enabled!" << std::endl;
		
		//设置开关
		HasNoSkillCD = true;
	}
}
void DisableNoSkillCD(bool& HasNoSkillCD)
{
	if (HasNoSkillCD == false)
	{
		std::cout << "NoSkillCD is OFF NOW!" << std::endl;
	}
	else
	{
		//关闭0CD
		MEM<BYTE>::WriteMemory((uintptr_t)hModule_NieRAutomata + SKILL_COOL_DOWN_HOOK_ADDR, SkillCD_the_Former);
		std::cout << "No SkillCD Disabled!" << std::endl;
		
		//设置开关
		HasNoSkillCD = false;
	}
}

//关于无限跳
bool HasInfiniteJmp = false;
void EnableInfiniteJmp(bool& HasInfiniteJmp)
{
	if (HasInfiniteJmp == true)
	{
		std::cout << "Infinite Jump is ON NOW!" << std::endl;
	}
	else
	{
		//开启无限跳
		AnyWriteMemory((uintptr_t)hModule_NieRAutomata + DOUBLE_JUMP_HOOK_ADDR_1, (LPVOID)InfiniteJmp_the_Latter_1, 0x6);
		//MEM<BYTE>::WriteMemory((uintptr_t)hModule_NieRAutomata + HOOKOFFSET::DOUBLE_JUMP_HOOK_ADDR_2, InfiniteJmp_the_Latter_2);
		std::cout << "Infinite Jump Enabled!" << std::endl;
		
		//设置开关
		HasInfiniteJmp = true;
	}
}
void DisableInfiniteJmp(bool& HasInfiniteJmp)
{
	if (HasInfiniteJmp == false)
	{
		std::cout << "Infinite Jump is OFF NOW!" << std::endl;
	}
	else
	{
		//关闭无限跳
		AnyWriteMemory((uintptr_t)hModule_NieRAutomata + DOUBLE_JUMP_HOOK_ADDR_1, (LPVOID)InfiniteJmp_the_Former_1,0x6);
		//MEM<BYTE>::WriteMemory((uintptr_t)hModule_NieRAutomata + HOOKOFFSET::DOUBLE_JUMP_HOOK_ADDR_2, InfiniteJmp_the_Former_2);
		std::cout << "Infinite Jump Disabled!" << std::endl;
		
		//设置开关
		HasInfiniteJmp = false;
	}
}

//关于移动速度
void EnableNxSpeedRate(uintptr_t PlayerEntity)
{
		//输入自定义移速及时长
		float ManualSpeedRate{ 0 };
		float ManualSpeedMODLastTime{ 0 };
		std::cout << "Input Your Speed Rate" << std::endl;
		std::cin >> ManualSpeedRate;
		std::cout << "Input Your Speed MOD Last Time" << std::endl;
		std::cin >> ManualSpeedMODLastTime;

		//写入
		MEM<float>::WriteMemory(PlayerEntity + MOVE_SPEED_UP_LAST_TIME, ManualSpeedMODLastTime);
		MEM<float>::WriteMemory(PlayerEntity + MOVE_SPEED_UP_LAST_TIME + 0x4, ManualSpeedMODLastTime);
		MEM<float>::WriteMemory(PlayerEntity + MOVE_SPEED_UP_RATE, ManualSpeedRate);
		std::cout << "Nx Speed Rate Enabled!" << std::endl;
}
void DisableNxSpeedRate(uintptr_t PlayerEntity)
{
	    //用于清零
	    INT64 _0TEMP{ 0 };

		MEM<INT64>::WriteMemory(PlayerEntity + MOVE_SPEED_UP_LAST_TIME, _0TEMP);
		std::cout << "Nx Speed Rate Disabled!" << std::endl;
}

//关于自定义伤害倍率
bool IsManualDamageRateON = false;
void EnableManualDamageRate(bool& IsManualDamageRateON)
{
	if (IsManualDamageRateON == true)
	{
		std::cout << "Manual Damage Rate IS ON NOW!" << std::endl;
	}
	else 
	{
		//输入自定义倍率
		int ManualDamageRate{ 0 };
		std::cout << "Input Your Damage Rate :" << std::endl;
		std::cin >> ManualDamageRate;
		
		//向CODECAVE写入自定义倍率
		MEM<int>::WriteMemory((uintptr_t)hModule_NieRAutomata + CODE_CAVE_ADDR, ManualDamageRate);

		//挂钩子
		AnyWriteMemory((uintptr_t)hModule_NieRAutomata + MANUAL_DAMAGE_RATE_HOOK_ADDR, (LPVOID)MANUAL_DAMAGE_RATE_HOOK_ADDR_Latter, 0x6);
		std::cout << "Manual Damage Rate Enabled!" << std::endl;
		
		//设置开关
		IsManualDamageRateON = true;
	}
}
void DisableManualDamageRate(bool& IsManualDamageRateON)
{
	if (IsManualDamageRateON == false)
	{
		std::cout << "Manual Damage Rate IS OFF NOW!" << std::endl;
	}
	else
	{
		//卸载钩子
		AnyWriteMemory((uintptr_t)hModule_NieRAutomata + MANUAL_DAMAGE_RATE_HOOK_ADDR, (LPVOID)MANUAL_DAMAGE_RATE_HOOK_ADDR_Former, 0x6);
		std::cout << "Manual Damage Rate Disabled!" << std::endl;

		//设置开关
		IsManualDamageRateON = false;
	}
}

//关于武器升级无消耗
bool IsWeaponLevelUpNoCost = false;
void EnableWeaponLevelUpNoCost(bool& IsWeaponLevelUpNoCost)
{
	if (IsWeaponLevelUpNoCost == true)
	{
		std::cout << "Weapon Level Up No Cost Is ON NOW!" << std::endl;
	}
	else
	{
		//挂钩子
		AnyWriteMemory((uintptr_t)hModule_NieRAutomata + WEAPON_LEVELUP_NO_COST_HOOK_ADDR, (LPVOID)WEAPON_LEVELUP_NO_COST_HOOK_ADDR_Latter, 0x8);
		std::cout << "Weapon Level Up No Cost Enabled!" << std::endl;
		
		//设置开关
		IsWeaponLevelUpNoCost = true;
	}
}
void DisableWeaponLevelUpNoCost(bool& IsWeaponLevelUpNoCost)
{
	if (IsWeaponLevelUpNoCost == false)
	{
		std::cout << "Weapon Level Up No Cost Is OFF NOW!" << std::endl;
	}
	else 
	{
		//卸载钩子
		AnyWriteMemory((uintptr_t)hModule_NieRAutomata + WEAPON_LEVELUP_NO_COST_HOOK_ADDR, (LPVOID)WEAPON_LEVELUP_NO_COST_HOOK_ADDR_Former, 0x8);
		std::cout << "Weapon Level Up No Cost Disabled!" << std::endl;
		
		//设置开关
		IsWeaponLevelUpNoCost = false;
	}
}

//关于芯片插槽消耗降低为1
bool IsChipCostLeast = false;
void EnableChipCostLeast(bool& IsChipCostLeast)
{
	if (IsChipCostLeast == true)
	{
		std::cout << "Chip Cost Least Is ON NOW!" << std::endl;
	}
	else 
	{
		//挂钩子
		AnyWriteMemory((uintptr_t)hModule_NieRAutomata + CHIP_COST_LEAST_HOOK_ADDR, (LPVOID)CHIP_COST_LEAST_HOOK_ADDR_Latter, 0x7);
		std::cout << "Chip Cost Least Enabled!" << std::endl;

		//设置开关
		IsChipCostLeast = true;
	}
}
void DisableChipCostLeast(bool& IsChipCostLeast)
{
	if (IsChipCostLeast == false)
	{
		std::cout << "Chip Cost Least Is OFF NOW!" << std::endl;
	}
	else
	{
		//卸载钩子
		AnyWriteMemory((uintptr_t)hModule_NieRAutomata + CHIP_COST_LEAST_HOOK_ADDR, (LPVOID)CHIP_COST_LEAST_HOOK_ADDR_Former, 0x7);
		std::cout << "Chip Cost Least Disabled!" << std::endl;

		//设置开关
		IsChipCostLeast = false;
	}
}

//关于POD升级无消耗
bool IsPodLevelUpNoCost = false;
void EnablePodLevelUpNoCost(bool& IsPodLevelUpNoCost)
{
	if (IsPodLevelUpNoCost == true)
	{
		std::cout << "Pod Level Up No Cost Is ON NOW!" << std::endl;
	}
	else
	{
		//挂钩子
		AnyWriteMemory((uintptr_t)hModule_NieRAutomata + POD_LEVEL_UP_NO_COST_HOOK_ADDR, (LPVOID)POD_LEVEL_UP_NO_COST_HOOK_ADDR_Latter, 0x8);
		std::cout << "Pod Level Up No Cost Enabled!" << std::endl;

		//设置开关
		IsPodLevelUpNoCost = true;
	}
}
void DisablePodLevelUpNoCost(bool& IsPodLevelUpNoCost)
{
	if (IsPodLevelUpNoCost == false)
	{
		std::cout << "Pod Level Up No Cost Is OFF NOW!" << std::endl;
	}
	else
	{
		//卸载钩子
		AnyWriteMemory((uintptr_t)hModule_NieRAutomata + POD_LEVEL_UP_NO_COST_HOOK_ADDR, (LPVOID)POD_LEVEL_UP_NO_COST_HOOK_ADDR_Former, 0x8);
		std::cout << "Pod Level Up No Cost Disabled!" << std::endl;

		//设置开关
		IsPodLevelUpNoCost = false;
	}
}

//关于钓鱼
bool IsFishHooked = false;
void EnableFishManually(bool& IsFishHooked)
{
	if (IsFishHooked == true)
	{
		std::cout << "FishManually is ON NOW!" << std::endl;
	}
	else 
	{ 
		//接收输入
		int idx{ 0 };
		std::cout << "Input the Index Of the Fish You Want:" << std::endl;
		std::cin >> std::hex >> idx >> std::dec;
		
		//写入fishcave
		MEM<int>::WriteMemory((uintptr_t)hModule_NieRAutomata + FISH_CAVE_ADDR - 0x4, idx);
		AnyWriteMemory((uintptr_t)hModule_NieRAutomata + FISH_CAVE_ADDR, (LPVOID)FishHookCODE, 8);
		
		//挂钩子
		MEM<BYTE>::WriteMemory((uintptr_t)hModule_NieRAutomata + FISH_RELOC_ADDR, FISH_RELOC_ADDR_Latter);
		std::cout << "FishManually Enabled" << std::endl;
	}
}
void DisableFishManually(bool& IsFishHooked)
{
	if (IsFishHooked == false)
	{
		std::cout << "FishManually is OFF NOW!" << std::endl;
	}
	else
	{
		//卸钩子
		MEM<BYTE>::WriteMemory((uintptr_t)hModule_NieRAutomata + FISH_RELOC_ADDR, FISH_RELOC_ADDR_Former);
		std::cout << "FishManually Disabled" << std::endl;
	}
}

void showName_Index()
{
	std::cout << "2A:鉄パイプ                |29:Pod042" << std::endl;
	std::cout << "28:壊れた銃                |27:バッテリー" << std::endl;
	std::cout << "26:ガスボンベ              |25:タイヤ" << std::endl;
	std::cout << "24:機械生命体の頭部        |23:淡水エイ型機械生命体" << std::endl;
	std::cout << "22:ウバザメ型機械生命体    |21:アロワナ型機械生命体" << std::endl;
	std::cout << "20:カブトガニ機械生命体    |1F:アジ型機械生命体" << std::endl;
	std::cout << "1E:シーラカンス型機械生命体|1D:タイ型機械生命体" << std::endl;
	std::cout << "1C:ヒトデ型機械生命体      |1B:カジキ型機械生命体" << std::endl;
	std::cout << "1A:フグ型機械生命体        |19:ダルマウオ型機械生命体" << std::endl;
	std::cout << "18:フナ型機械生命体        |17:ピラルク型機械生命体" << std::endl;
	std::cout << "16:コイ型機械生命体        |15:メダカ型機械生命体" << std::endl;
	std::cout << "14:ウバザメ                |13:タイ" << std::endl;
	std::cout << "12:ヒトデ                  |11:カブトムシウオ" << std::endl;
	std::cout << "10:カブトガニ              |0F:アジ" << std::endl;
	std::cout << "0E:カジキ                  |0D:フグ" << std::endl;
	std::cout << "0C:シーラカンス            |0B:リョウガン" << std::endl;
	std::cout << "0A:ミジンコ                |09:アブラ" << std::endl;
	std::cout << "08:ピラルク                |07:淡水エイ" << std::endl;
	std::cout << "06:毛ゴイ                  |05:コイ" << std::endl;
	std::cout << "04:ダルマウオ              |03:フナ" << std::endl;
	std::cout << "02:メダカ                  |01:フタくび" << std::endl;
	std::cout << "00:アロワナ" << std::endl;
}

//预先写好MyCodeBuffer
void PreWriteMyCodeBuffer2CodeCave()
{
	AnyWriteMemory((uintptr_t)hModule_NieRAutomata + CODE_CAVE_ADDR, (LPVOID)MyCodeBuffer, 0x90);
}
void RestoreCodeCave()
{
	AnyWriteMemory((uintptr_t)hModule_NieRAutomata + CODE_CAVE_ADDR, (LPVOID)ZEROMEMO, 0x90);
}
