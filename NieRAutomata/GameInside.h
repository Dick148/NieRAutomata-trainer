#pragma once
#include "GOFFSET.h"  // 包含偏移量定义

struct ItemInfo
{
    uint32_t ItemID;
	char Padding[4]; // 对齐填充
	uint32_t ItemAmount;
};
static_assert(sizeof(ItemInfo) == 0xC, "ItemInfo structure size is incorrect.");

struct Chip
{
    uint32_t NameID;
    uint32_t TypeID;
    uint32_t EnhanceLv;
    uint32_t SlotOccupy;
    char Padding[0x20];
};
static_assert(sizeof(Chip) == 0x30, "Chip structure size is incorrect.");

struct Weapon_brief
{
    uint32_t WeaponID;
    uint32_t Weapon_EnhanceLv;
    char Padding[0x0C];
};
static_assert(sizeof(Weapon_brief) == 0x14, "Weapon_brief structure size is incorrect.");

struct WeaponID2WeaponKeyFlag
{
    uint32_t WeaponID;
    uint32_t WeaponKeyFlag;
    char Padding[0x334];
};
static_assert(sizeof(WeaponID2WeaponKeyFlag) == 0x33C, "WeaponID2WeaponKeyFlag structure size is incorrect.");

struct Weapon_ATK_Range_by_level
{
    uint32_t ATK_lowest;
    uint32_t ATK_highest;
    char Padding[0x18];
};
static_assert(sizeof(Weapon_ATK_Range_by_level) == 0x20, "Weapon_ATK_Range_by_level structure size is incorrect.");

struct Weapon_specific
{
    uint32_t WeaponKeyFlag;
    uint32_t unk1;
    Weapon_ATK_Range_by_level ATK_RANGE[4];
};
static_assert(sizeof(Weapon_specific) == 0x88, "Weapon_specific structure size is incorrect.");

struct currentLvAttribute
{
    uint32_t ExpNeeded;
    uint32_t baseHP;
    uint32_t baseATK;
    uint32_t baseDEF;
    uint32_t Lv;
    uint32_t unkAtrbt;
    uint32_t someof_flag;
};
static_assert(sizeof(currentLvAttribute) == 0x1C, "currentLvAttribute structure size is incorrect.");

class GameInside
{
public:
    uintptr_t GameImageBase;
    //player
    uintptr_t PlayerEntity;
    //item
    uintptr_t _ArrayAddr_OF_ITEM_LIST_INDEX_TO_MEMO_INDEX_;
    uintptr_t _ArrayAddr_OF_ITEM_LIST_INDEX_TO_ITEM_ID_;
	uintptr_t _ArrayAddr_OF_ITEM_IN_MEMO_;
    
    int _ITEM_TOTAL_COUNT_;
    int _CURRENT_ITEM_LIST_INDEX_;
    //chip
    int _CHIP_LIST_CURRENT_INDEX_;
    int _CHIP_LIST_CURRENTPAGE_TOTAL_COUNT_;
    
    uintptr_t _ArrayAddr_OF_LIST_INDEX_2_MEMO_INDEX_;
    uintptr_t _ArrayAddr_OF_CHIP_IN_MEMO_;

public:
    GameInside();
    //初始化
    bool Initialize(uintptr_t imageBase);
    //刷新当前物品列表索引和总物品数量
    void RefreshData();

    //内存操作
    uint32_t ReadItemIdByIndex(int listIndex);
    uint32_t ReadMemoIndexByIndex(int listIndex);
	ItemInfo ReadItemInfoByMemoIndex(int memoIndex);
};

