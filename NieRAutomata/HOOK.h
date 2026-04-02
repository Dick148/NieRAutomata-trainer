#pragma once
#include "stdafx.h"

//用于清空CODECAVE
constexpr BYTE ZEROMEMO[0x90] = { 0 };

//不走模板
void AnyWriteMemory(uintptr_t AimAddress,LPVOID Buffer ,DWORD size);

/***********************************************************************************************************/
//关于无敌
extern bool IsInvincible;//无敌开关
constexpr BYTE Invincible_the_Former = 0x00;//原值
constexpr BYTE Invincible_the_Latter = 0x80;//改值

void EnableInvincible(bool& IsInvincible);//修改
void DisableInvincible(bool& IsInvincible);//复原
/***********************************************************************************************************/
//关于技能0CD
extern bool HasNoSkillCD;//0CD开关
constexpr BYTE SkillCD_the_Former = 0xC8;//原值
constexpr BYTE SkillCD_the_Latter = 0xC9;//改值

void EnableNoSkillCD(bool& HasNoSkillCD);//修改
void DisableNoSkillCD(bool& HasNoSkillCD);//复原
/***********************************************************************************************************/
//关于无限跳
extern bool HasInfiniteJmp;//无限跳开关
constexpr BYTE InfiniteJmp_the_Former_1[] = {
	0x0F,0x8D,0xD4,0x00,0x00,0x00 /*jnl NieRAutomata.exe+0047E258*/
};//原值1
constexpr BYTE InfiniteJmp_the_Latter_1[] = {
	0x90,0x90,0x90,0x90,0x90,0x90 /*nop nop nop nop nop nop*/
};//改值1
constexpr BYTE InfiniteJmp_the_Former_2 = 0x7C;//原值2
constexpr BYTE InfiniteJmp_the_Latter_2 = 0xEB;//改值2

void EnableInfiniteJmp(bool& HasInfiniteJmp);//修改
void DisableInfiniteJmp(bool& HasInfiniteJmp);//复原
/***********************************************************************************************************/
//关于移动速度
void EnableNxSpeedRate(uintptr_t PlayerEntity);//写入
void DisableNxSpeedRate(uintptr_t PlayerEntity);//清零
/***********************************************************************************************************/
//关于自定义伤害倍率,code从 ptr [MyCodeBuffer+10] —— ptr [MyCodeBuffer+30]
extern bool IsManualDamageRateON;//自定义伤害倍率开关
//自定义倍率位于dword ptr[MyCodeBuffer]
constexpr BYTE MANUAL_DAMAGE_RATE_HOOK_ADDR_Former[] = {
	0x29,0x9F,0x58,0x28,0x00,0x00 /*sub [rdi+00000858],ebx*/
};//原指令
constexpr BYTE MANUAL_DAMAGE_RATE_HOOK_ADDR_Latter[] = {
	0xE9,0x93,0x8D,0x28,0x01,/*jmp NieRAutomata.exe+018F6210*/
	0x90                     /*nop*/
};//改指令
void EnableManualDamageRate(bool& IsManualDamageRateON);//挂钩子
void DisableManualDamageRate(bool& IsManualDamageRateON);//卸钩子
/***********************************************************************************************************/
//关于武器升级无消耗，code从 ptr [MyCodeBuffer+30] —— ptr [MyCodeBuffer+50]
extern bool IsWeaponLevelUpNoCost;//武器升级无消耗开关
constexpr BYTE WEAPON_LEVELUP_NO_COST_HOOK_ADDR_Former[] = {
	0x41,0x8B,0x9C,0xC5,0x94,0x00,0x00,0x00,                    /*mov ebx,[r13+rax*8+00000094]*/
};
constexpr BYTE WEAPON_LEVELUP_NO_COST_HOOK_ADDR_Latter[] = {
	0xE9,0x79,0x67,0x11,0x01,                                   /*jmp NieRAutomata.exe+018F6230*/
	0x90,0x90,0x90                                              /*nop nop nop*/
};
void EnableWeaponLevelUpNoCost(bool& IsWeaponLevelUpNoCost);//挂钩子
void DisableWeaponLevelUpNoCost(bool& IsWeaponLevelUpNoCost);//卸钩子
/***********************************************************************************************************/
//关于芯片插槽消耗降低为1，code从 ptr [MyCodeBuffer+50] —— ptr [MyCodeBuffer+70]
extern bool IsChipCostLeast;//芯片插槽消耗降低为1开关
constexpr BYTE CHIP_COST_LEAST_HOOK_ADDR_Former[] = {
	0x8B,0x84,0x39,0x60,0x1F,0x00,0x00                     /*mov eax,[rcx+rdi+00001F60]*/
};
constexpr BYTE CHIP_COST_LEAST_HOOK_ADDR_Latter[] = {
	0xE9,0xB4,0xE3,0x10,0x01,                              /*jmp NieRAutomata.exe+018F6250*/
	0x90,0x90                                              /*nop nop*/
};
void EnableChipCostLeast(bool& IsChipCostLeast);//挂钩子
void DisableChipCostLeast(bool& IsChipCostLeast);//卸钩子
/***********************************************************************************************************/
//关于POD升级无消耗，code从 ptr [MyCodeBuffer+70] —— ptr [MyCodeBuffer+90]
extern bool IsPodLevelUpNoCost;//POD升级无消耗开关
constexpr BYTE POD_LEVEL_UP_NO_COST_HOOK_ADDR_Former[] = {
	0x41,0x8B,0x9C,0xC4,0x94,0x00,0x00,0x00                /*mov ebx,dword ptr [r12+rax*8+00000094]*/
};
constexpr BYTE POD_LEVEL_UP_NO_COST_HOOK_ADDR_Latter[] = {
    0xE9,0x49,0x69,0x11,0x01,                              /*jmp NieRAutomata.exe+018F6270*/
	0x90,0x90,0x90                                         /*nop nop nop*/
};
void EnablePodLevelUpNoCost(bool& IsPodLevelUpNoCost);//挂钩子
void DisablePodLevelUpNoCost(bool& IsPodLevelUpNoCost);//卸钩子
/***********************************************************************************************************/
//关于钓鱼
extern bool IsFishHooked;//钓鱼挂钩子开关
constexpr BYTE FISH_RELOC_ADDR_Former = 0x21;
constexpr BYTE FISH_RELOC_ADDR_Latter = 0x19;
constexpr BYTE FishHookCODE[] = {
	0x8B,0x15,0xF6,0xFF,0xFF,0xFF,                         /*mov edx,[Fish]*/
	0x90,0x90                                              /*nop nop*/
};
void EnableFishManually(bool& IsFishHooked);
void DisableFishManually(bool& IsFishHooked);
void showName_Index();
/***********************************************************************************************************/
//预先写好MyCodeBuffer
constexpr BYTE MyCodeBuffer[0x90]
{ 
	//对齐0x00-0x0F
	0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,//0x00-0x0F
	//关于自定义伤害倍率,0x10-0x2F
	0x8B,0x05,0xEA,0xFF,0xFF,0xFF,                              /*mov eax,dword ptr [MyCodeBuffer]*/
	0x85,0xC0,                                                  /*test eax,eax*/
	0x74,0x03,                                                  /*je MyCodeBuffer + 1D*/
	0x0F,0xAF,0xD8,                                             /*imul ebx,eax*/
	0x29,0x9F,0x58,0x08,0x00,0x00,                              /*sub [rdi+00000858],ebx*/
	0xE9,0x56,0x72,0xD7,0xFE,                                   /*jmp NieRAutomata.exe+0066D47E*/
	0,0,0,0,0,0,0,0,                                            /*用于对齐MyCodeBuffer*/
	//关于武器升级无消耗，0x30-0x4F
	0x41,0xC7,0x84,0xC5,0x94,0x00,0x00,0x00,0x00,0x00,0x00,0x00,/*mov [r13+rax*8+00000094],00000000*/
	0x41,0x8B,0x9C,0xC5,0x94,0x00,0x00,0x00,                    /*mov ebx,[r13+rax*8+00000094]*/
	0xE9,0x71,0x98,0xEE,0xFE,                                   /*jmp NieRAutomata.exe+007DFABA*/
	0,0,0,0,0,0,0,                                              /*用于对齐MyCodeBuffer*/
	//关于芯片插槽消耗降低为1,0x50-0x6F
	0xC7,0x84,0x39,0x60,0x1F,0x00,0x00,0x01,0x00,0x00,0x00,     /*mov [rcx+rdi+00001F60],00000001*/
	0x8B,0x84,0x39,0x60,0x1F,0x00,0x00,                         /*mov eax,[rcx+rdi+00001F60]*/
	0xE9,0x37,0x1C,0xEF,0xFE,                                   /*jmp NieRAutomata.exe+007E7E9E*/
	0,0,0,0,0,0,0,0,0,   						                /*用于对齐MyCodeBuffer*/
	//关于POD升级无消耗,0x70-0x8F
	0x41,0xC7,0x84,0xC4,0x94,0x00,0x00,0x00,0x00,0x00,0x00,0x00,/*mov [r12+rax*8+00000094],00000000*/
	0x41,0x8B,0x9C,0xC4,0x94,0x00,0x00,0x00,                    /*mov ebx,[r12+rax*8+00000094]*/
	0xE9,0xA1,0x96,0xEE,0xFE,                                   /*jmp NieRAutomata.exe+007DF92A*/
	0,0,0,0,0,0,0                                               /*用于对齐MyCodeBuffer*/
};
void PreWriteMyCodeBuffer2CodeCave();//提前写入codecave
void RestoreCodeCave();//退出时恢复codecave