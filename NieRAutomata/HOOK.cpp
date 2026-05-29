#include "HOOK.h"

void AnyWriteMemory(uintptr_t AimAddress, LPVOID Buffer, DWORD size)
{
	struct iovec local  = { .iov_base = Buffer, .iov_len = size };
	struct iovec remote = { .iov_base = reinterpret_cast<void*>(AimAddress), .iov_len = size };
	ssize_t n = process_vm_writev(g_target_pid, &local, 1, &remote, 1, 0);
	if (n != static_cast<ssize_t>(size))
		throw std::runtime_error("Failed to write memory");
}

//�����޵�
bool IsInvincible = false;
void EnableInvincible(bool& IsInvincible)
{
	if (IsInvincible == true)
	{
		std::cout << "Invincible is ON Now!" << std::endl;
	}
	else
	{
		//�����޵�
		MEM<BYTE>::WriteMemory(g_ModuleBase_NieRAutomata + IS_INVINCIBLE_FLAG, Invincible_the_Latter);
		std::cout << "Invincible Enabled!" << std::endl;
		
		//���ÿ���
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
		//�ر��޵�
		MEM<BYTE>::WriteMemory(g_ModuleBase_NieRAutomata + IS_INVINCIBLE_FLAG, Invincible_the_Former);
		std::cout << "Invincible Disabled!" << std::endl;
		
		//���ÿ���
		IsInvincible = false;
	}
}

//���ڼ���0CD
bool HasNoSkillCD = false;
void EnableNoSkillCD(bool& HasNoSkillCD)
{
	if (HasNoSkillCD == true)
	{
		std::cout << "NoSkillCD is ON NOW!" << std::endl;
	}
	else
	{
		//����0CD
		MEM<BYTE>::WriteMemory(g_ModuleBase_NieRAutomata + SKILL_COOL_DOWN_HOOK_ADDR, SkillCD_the_Latter);
		std::cout << "No SkillCD Enabled!" << std::endl;
		
		//���ÿ���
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
		//�ر�0CD
		MEM<BYTE>::WriteMemory(g_ModuleBase_NieRAutomata + SKILL_COOL_DOWN_HOOK_ADDR, SkillCD_the_Former);
		std::cout << "No SkillCD Disabled!" << std::endl;
		
		//���ÿ���
		HasNoSkillCD = false;
	}
}

//����������
bool HasInfiniteJmp = false;
void EnableInfiniteJmp(bool& HasInfiniteJmp)
{
	if (HasInfiniteJmp == true)
	{
		std::cout << "Infinite Jump is ON NOW!" << std::endl;
	}
	else
	{
		//����������
		AnyWriteMemory(g_ModuleBase_NieRAutomata + DOUBLE_JUMP_HOOK_ADDR_1, (LPVOID)InfiniteJmp_the_Latter_1, 0x6);
		//MEM<BYTE>::WriteMemory(g_ModuleBase_NieRAutomata + HOOKOFFSET::DOUBLE_JUMP_HOOK_ADDR_2, InfiniteJmp_the_Latter_2);
		std::cout << "Infinite Jump Enabled!" << std::endl;
		
		//���ÿ���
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
		//�ر�������
		AnyWriteMemory(g_ModuleBase_NieRAutomata + DOUBLE_JUMP_HOOK_ADDR_1, (LPVOID)InfiniteJmp_the_Former_1,0x6);
		//MEM<BYTE>::WriteMemory(g_ModuleBase_NieRAutomata + HOOKOFFSET::DOUBLE_JUMP_HOOK_ADDR_2, InfiniteJmp_the_Former_2);
		std::cout << "Infinite Jump Disabled!" << std::endl;
		
		//���ÿ���
		HasInfiniteJmp = false;
	}
}

//�����ƶ��ٶ�
void EnableNxSpeedRate(uintptr_t PlayerEntity)
{
		//�����Զ������ټ�ʱ��
		float ManualSpeedRate{ 0 };
		float ManualSpeedMODLastTime{ 0 };
		std::cout << "Input Your Speed Rate" << std::endl;
		std::cin >> ManualSpeedRate;
		std::cout << "Input Your Speed MOD Last Time" << std::endl;
		std::cin >> ManualSpeedMODLastTime;

		//д��
		MEM<float>::WriteMemory(PlayerEntity + MOVE_SPEED_UP_LAST_TIME, ManualSpeedMODLastTime);
		MEM<float>::WriteMemory(PlayerEntity + MOVE_SPEED_UP_LAST_TIME + 0x4, ManualSpeedMODLastTime);
		MEM<float>::WriteMemory(PlayerEntity + MOVE_SPEED_UP_RATE, ManualSpeedRate);
		std::cout << "Nx Speed Rate Enabled!" << std::endl;
}
void DisableNxSpeedRate(uintptr_t PlayerEntity)
{
	    //��������
	    INT64 _0TEMP{ 0 };

		MEM<INT64>::WriteMemory(PlayerEntity + MOVE_SPEED_UP_LAST_TIME, _0TEMP);
		std::cout << "Nx Speed Rate Disabled!" << std::endl;
}

//�����Զ����˺�����
bool IsManualDamageRateON = false;
void EnableManualDamageRate(bool& IsManualDamageRateON)
{
	if (IsManualDamageRateON == true)
	{
		std::cout << "Manual Damage Rate IS ON NOW!" << std::endl;
	}
	else 
	{
		//�����Զ��屶��
		int ManualDamageRate{ 0 };
		std::cout << "Input Your Damage Rate :" << std::endl;
		std::cin >> ManualDamageRate;
		
		//��CODECAVEд���Զ��屶��
		MEM<int>::WriteMemory(g_ModuleBase_NieRAutomata + CODE_CAVE_ADDR, ManualDamageRate);

		//�ҹ���
		AnyWriteMemory(g_ModuleBase_NieRAutomata + MANUAL_DAMAGE_RATE_HOOK_ADDR, (LPVOID)MANUAL_DAMAGE_RATE_HOOK_ADDR_Latter, 0x6);
		std::cout << "Manual Damage Rate Enabled!" << std::endl;
		
		//���ÿ���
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
		//ж�ع���
		AnyWriteMemory(g_ModuleBase_NieRAutomata + MANUAL_DAMAGE_RATE_HOOK_ADDR, (LPVOID)MANUAL_DAMAGE_RATE_HOOK_ADDR_Former, 0x6);
		std::cout << "Manual Damage Rate Disabled!" << std::endl;

		//���ÿ���
		IsManualDamageRateON = false;
	}
}

//������������������
bool IsWeaponLevelUpNoCost = false;
void EnableWeaponLevelUpNoCost(bool& IsWeaponLevelUpNoCost)
{
	if (IsWeaponLevelUpNoCost == true)
	{
		std::cout << "Weapon Level Up No Cost Is ON NOW!" << std::endl;
	}
	else
	{
		//�ҹ���
		AnyWriteMemory(g_ModuleBase_NieRAutomata + WEAPON_LEVELUP_NO_COST_HOOK_ADDR, (LPVOID)WEAPON_LEVELUP_NO_COST_HOOK_ADDR_Latter, 0x8);
		std::cout << "Weapon Level Up No Cost Enabled!" << std::endl;
		
		//���ÿ���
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
		//ж�ع���
		AnyWriteMemory(g_ModuleBase_NieRAutomata + WEAPON_LEVELUP_NO_COST_HOOK_ADDR, (LPVOID)WEAPON_LEVELUP_NO_COST_HOOK_ADDR_Former, 0x8);
		std::cout << "Weapon Level Up No Cost Disabled!" << std::endl;
		
		//���ÿ���
		IsWeaponLevelUpNoCost = false;
	}
}

//����оƬ������Ľ���Ϊ1
bool IsChipCostLeast = false;
void EnableChipCostLeast(bool& IsChipCostLeast)
{
	if (IsChipCostLeast == true)
	{
		std::cout << "Chip Cost Least Is ON NOW!" << std::endl;
	}
	else 
	{
		//�ҹ���
		AnyWriteMemory(g_ModuleBase_NieRAutomata + CHIP_COST_LEAST_HOOK_ADDR, (LPVOID)CHIP_COST_LEAST_HOOK_ADDR_Latter, 0x7);
		std::cout << "Chip Cost Least Enabled!" << std::endl;

		//���ÿ���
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
		//ж�ع���
		AnyWriteMemory(g_ModuleBase_NieRAutomata + CHIP_COST_LEAST_HOOK_ADDR, (LPVOID)CHIP_COST_LEAST_HOOK_ADDR_Former, 0x7);
		std::cout << "Chip Cost Least Disabled!" << std::endl;

		//���ÿ���
		IsChipCostLeast = false;
	}
}

//����POD����������
bool IsPodLevelUpNoCost = false;
void EnablePodLevelUpNoCost(bool& IsPodLevelUpNoCost)
{
	if (IsPodLevelUpNoCost == true)
	{
		std::cout << "Pod Level Up No Cost Is ON NOW!" << std::endl;
	}
	else
	{
		//�ҹ���
		AnyWriteMemory(g_ModuleBase_NieRAutomata + POD_LEVEL_UP_NO_COST_HOOK_ADDR, (LPVOID)POD_LEVEL_UP_NO_COST_HOOK_ADDR_Latter, 0x8);
		std::cout << "Pod Level Up No Cost Enabled!" << std::endl;

		//���ÿ���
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
		//ж�ع���
		AnyWriteMemory(g_ModuleBase_NieRAutomata + POD_LEVEL_UP_NO_COST_HOOK_ADDR, (LPVOID)POD_LEVEL_UP_NO_COST_HOOK_ADDR_Former, 0x8);
		std::cout << "Pod Level Up No Cost Disabled!" << std::endl;

		//���ÿ���
		IsPodLevelUpNoCost = false;
	}
}

//���ڵ���
bool IsFishHooked = false;
void EnableFishManually(bool& IsFishHooked)
{
	if (IsFishHooked == true)
	{
		std::cout << "FishManually is ON NOW!" << std::endl;
	}
	else 
	{ 
		//��������
		int idx{ 0 };
		std::cout << "Input the Index Of the Fish You Want:" << std::endl;
		std::cin >> std::hex >> idx >> std::dec;
		
		//д��fishcave
		MEM<int>::WriteMemory(g_ModuleBase_NieRAutomata + FISH_CAVE_ADDR - 0x4, idx);
		AnyWriteMemory(g_ModuleBase_NieRAutomata + FISH_CAVE_ADDR, (LPVOID)FishHookCODE, 8);
		
		//�ҹ���
		MEM<BYTE>::WriteMemory(g_ModuleBase_NieRAutomata + FISH_RELOC_ADDR, FISH_RELOC_ADDR_Latter);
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
		//ж����
		MEM<BYTE>::WriteMemory(g_ModuleBase_NieRAutomata + FISH_RELOC_ADDR, FISH_RELOC_ADDR_Former);
		std::cout << "FishManually Disabled" << std::endl;
	}
}

void showName_Index()
{
	std::cout << "2A:⟥ѥ���                |29:Pod042" << std::endl;
	std::cout << "28:���줿�|                |27:�Хåƥ�`" << std::endl;
	std::cout << "26:�����ܥ��              |25:������" << std::endl;
	std::cout << "24:�Cе��������^��        |23:��ˮ�����͙Cе������" << std::endl;
	std::cout << "22:���Х����͙Cе������    |21:��������͙Cе������" << std::endl;
	std::cout << "20:���֥ȥ��˙Cе������    |1F:�����͙Cе������" << std::endl;
	std::cout << "1E:���`�饫���͙Cе������|1D:�����͙Cе������" << std::endl;
	std::cout << "1C:�ҥȥ��͙Cе������      |1B:�������͙Cе������" << std::endl;
	std::cout << "1A:�ե��͙Cе������        |19:����ޥ����͙Cе������" << std::endl;
	std::cout << "18:�ե��͙Cе������        |17:�ԥ�륯�͙Cе������" << std::endl;
	std::cout << "16:�����͙Cе������        |15:������͙Cе������" << std::endl;
	std::cout << "14:���Х���                |13:����" << std::endl;
	std::cout << "12:�ҥȥ�                  |11:���֥ȥॷ����" << std::endl;
	std::cout << "10:���֥ȥ���              |0F:����" << std::endl;
	std::cout << "0E:������                  |0D:�ե�" << std::endl;
	std::cout << "0C:���`�饫��            |0B:��祦����" << std::endl;
	std::cout << "0A:�ߥ���                |09:���֥�" << std::endl;
	std::cout << "08:�ԥ�륯                |07:��ˮ����" << std::endl;
	std::cout << "06:ë����                  |05:����" << std::endl;
	std::cout << "04:����ޥ���              |03:�ե�" << std::endl;
	std::cout << "02:�����                  |01:�ե�����" << std::endl;
	std::cout << "00:�������" << std::endl;
}

//Ԥ��д��MyCodeBuffer
void PreWriteMyCodeBuffer2CodeCave()
{
	AnyWriteMemory(g_ModuleBase_NieRAutomata + CODE_CAVE_ADDR, (LPVOID)MyCodeBuffer, 0x90);
}
void RestoreCodeCave()
{
	AnyWriteMemory(g_ModuleBase_NieRAutomata + CODE_CAVE_ADDR, (LPVOID)ZEROMEMO, 0x90);
}
