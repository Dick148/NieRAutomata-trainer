#include "stdafx.h"
//直接读取到本进程memory
static ItemInfo g_ItemInfoArray[0x200]{ 0 };
static int      g_ItemListIndex2MemoIndexArray[0x200]{ 0 };
static int      g_ItemListIndex2ItemIDArray[0x200]{ 0 };

int main()
{
    // 窗口初始配置
    HWND hwnd = GetConsoleWindow();
    if (hwnd != NULL)
    {
        // 设置窗口大小
        RECT rect;
        rect.left = 0;
        rect.top = 40;
        rect.right = 610;
        rect.bottom = 650;
        MoveWindow(hwnd, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, TRUE);

        // 设置窗口始终置顶
        SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
    }


    // 全局变量初始化
    Global_Init();
    
    //写入CODECAVE
    PreWriteMyCodeBuffer2CodeCave();
    
    //循环
    while (1)
    {
        ReadProcessMemory
        (
            hProcess,
            (LPCVOID)(g_GameInside._ArrayAddr_OF_ITEM_LIST_INDEX_TO_MEMO_INDEX_),
            (LPVOID)g_ItemListIndex2MemoIndexArray,
            g_GameInside._ITEM_TOTAL_COUNT_ * sizeof(int),
            0
        );
        ReadProcessMemory
        (
            hProcess,
            (LPCVOID)(g_GameInside._ArrayAddr_OF_ITEM_LIST_INDEX_TO_ITEM_ID_),
            (LPVOID)g_ItemListIndex2ItemIDArray,
            g_GameInside._ITEM_TOTAL_COUNT_ * sizeof(int),
            0
        );
        ReadProcessMemory
        (
            hProcess,
            (LPCVOID)(g_GameInside._ArrayAddr_OF_ITEM_IN_MEMO_),
            (LPVOID)g_ItemInfoArray,
            g_GameInside._ITEM_TOTAL_COUNT_ * sizeof(ItemInfo),
            0
        );

        uint32_t selector{ 0 };
        std::cout << "Input \"0\" for exit process" << std::endl;
        std::cout << "Input \"1\" for re_initialize" << std::endl;
        std::cout << "Input \"2\" for traverse all item" << std::endl;
        std::cout << "Input \"3\" for show current item infomation" << std::endl;
        std::cout << "(INCORRECT for 素材 AND ONLY for 全てのアイテム)" << std::endl;
        std::cout << "Input \"4\" for Enable Invincible" << std::endl;
        std::cout << "Input \"5\" for Disable Invincible" << std::endl;
        std::cout << "Input \"6\" for Enable NO Skill CD" << std::endl;
        std::cout << "Input \"7\" for Disable NO Skill CD" << std::endl;
        std::cout << "Input \"8\" for Enable Infinite Jump" << std::endl;
        std::cout << "Input \"9\" for Disable Infinite Jump" << std::endl;
        std::cout << "Input \"10\" for Set Speed Rate" << std::endl;
        std::cout << "Input \"11\" for Cancle Speed Rate" << std::endl;
        std::cout << "Input \"12\" for Set Damage Rate" << std::endl;
        std::cout << "Input \"13\" for Cancle Damage Rate" << std::endl;
        std::cout << "Input \"14\" for Enable Weapon Level Up No Cost" << std::endl;
        std::cout << "Input \"15\" for Disable Weapon Level Up No Cost" << std::endl;
        std::cout << "Input \"16\" for Enable Chip Cost Least" << std::endl;
        std::cout << "Input \"17\" for Disable Chip Cost Least" << std::endl;
        std::cout << "Input \"18\" for Enable Pod Level Up No Cost" << std::endl;
        std::cout << "Input \"19\" for Disable Pod Level Up No Cost" << std::endl;
        std::cout << "Input \"20\" for EnableFishManually" << std::endl;
        std::cout << "Input \"21\" for DisableFishManually" << std::endl;
        std::cout << "Input \"22\" for Display FishName -- Index" << std::endl;
        std::cout << "Input \"23\" for Display Current Chip Info" << std::endl;
        std::cout << "Input \"24\" for Change Current Chip attribute" << std::endl;
        std::cout << "Input \"25\" for Display Current Player Attribute" << std::endl;
        std::cout << "Input \"26\" for Change Some Current Attribute" << std::endl;

        std::cin >> selector;
        //接收用户输入
        switch (selector)
        {
        case 0: 
           {
            // 清理
            Global_Cleanup();
            goto EXIT;
            }
        case 1:
           {
            g_GameInside.RefreshData();
            system("pause");
            system("cls");
            break;
            }
        case 2:
           {
            for (size_t i = 0; i < g_GameInside._ITEM_TOTAL_COUNT_; i++)
               {
                std::cout << "++++++++++++++++++++++++++++++++" << std::endl;
                std::cout << "Item ID: " << g_ItemInfoArray[i].ItemID << std::endl;
                std::cout << "Item Amount: " << g_ItemInfoArray[i].ItemAmount << std::endl;
                std::cout << "Item Address In Memo: 0x" << std::hex << (g_GameInside._ArrayAddr_OF_ITEM_IN_MEMO_ + (i * sizeof(ItemInfo))) << std::dec << std::endl;
                }
            system("pause");
            system("cls");
            break;
            }
        case 3:
           {
            uint32_t currentItemIndex = g_GameInside._CURRENT_ITEM_LIST_INDEX_;
            std::cout << "Item ID: " << g_ItemListIndex2ItemIDArray[currentItemIndex] << std::endl;
            std::cout << "Item Address in Memo: 0x" << std::hex << g_GameInside._ArrayAddr_OF_ITEM_IN_MEMO_ + g_ItemListIndex2MemoIndexArray[currentItemIndex] * sizeof(ItemInfo) << std::dec << std::endl;
            system("pause");
            system("cls");
            break;
            }
        case 4:
           {
            EnableInvincible(IsInvincible);
            system("pause");
            system("cls");
            break;
            }
        case 5: 
           {
            DisableInvincible(IsInvincible);
            system("pause");
            system("cls");
            break;
            }
        case 6:
           {
            EnableNoSkillCD(HasNoSkillCD);
            system("pause");
            system("cls");
            break;
            }
        case 7:
           {
            DisableNoSkillCD(HasNoSkillCD);
            system("pause");
            system("cls");
            break;
            }
        case 8:
           {
            EnableInfiniteJmp(HasInfiniteJmp);
            system("pause");
            system("cls");
            break;
            }
        case 9:
           {
            DisableInfiniteJmp(HasInfiniteJmp);
            system("pause");
            system("cls");
            break;
            }
        case 10:
           {
            EnableNxSpeedRate(g_GameInside.PlayerEntity);
            system("pause");
            system("cls");
            break;
            }
        case 11:
           {
            DisableNxSpeedRate(g_GameInside.PlayerEntity);
            system("pause");
            system("cls");
            break;
            }
        case 12:
           {
            EnableManualDamageRate(IsManualDamageRateON);
            system("pause");
            system("cls");
            break;
            }
        case 13:
        {
            DisableManualDamageRate(IsManualDamageRateON);
            system("pause");
            system("cls");
            break;
        }
        case 14:
        {
            EnableWeaponLevelUpNoCost(IsWeaponLevelUpNoCost);
            system("pause");
            system("cls");
            break;
        }
        case 15:
        {
            DisableWeaponLevelUpNoCost(IsWeaponLevelUpNoCost);
            system("pause");
            system("cls");
            break;
        }
        case 16:
        {
            EnableChipCostLeast(IsChipCostLeast);
            system("pause");
            system("cls");
            break;
        }
        case 17:
        {
            DisableChipCostLeast(IsChipCostLeast);
            system("pause");
            system("cls");
            break;
        }
        case 18:
        {
            EnablePodLevelUpNoCost(IsPodLevelUpNoCost);
            system("pause");
            system("cls");
            break;
        }
        case 19:
        {
            DisablePodLevelUpNoCost(IsPodLevelUpNoCost);
            system("pause");
            system("cls");
            break;
        }
        case 20:
        {
            EnableFishManually(IsFishHooked);
            system("pause");
            system("cls");
            break;
        }
        case 21:
        {
            DisableFishManually(IsFishHooked);
            system("pause");
            system("cls");
            break;
        }
        case 22:
        {
            showName_Index();
            system("pause");
            system("cls");
            break;
        }
        case 23:
        {
            uint32_t currentChipMemoIndex = MEM<uint32_t>::ReadMemory(g_GameInside._ArrayAddr_OF_LIST_INDEX_2_MEMO_INDEX_ + g_GameInside._CHIP_LIST_CURRENT_INDEX_ * sizeof(int));
			uintptr_t currentChipMemoAddr = g_GameInside._ArrayAddr_OF_CHIP_IN_MEMO_ + currentChipMemoIndex * sizeof(Chip);
			Chip currentChip = MEM<Chip>::ReadMemory(currentChipMemoAddr);
            std::cout << "地址 : 0x" << std::hex << currentChipMemoAddr << std::dec << std::endl;
            std::cout << "NameID :" << currentChip.NameID << std::endl;
            std::cout << "TypeID :" << currentChip.TypeID << std::endl;
            std::cout << "强化等级 :" << currentChip.EnhanceLv << std::endl;
            std::cout << "占用插槽 :" << currentChip.SlotOccupy << std::endl;
            system("pause");
            system("cls");
            break;
        }
        case 24:
        {
            uint32_t temp{ 0 };
            uint32_t currentChipMemoIndex = MEM<uint32_t>::ReadMemory(g_GameInside._ArrayAddr_OF_LIST_INDEX_2_MEMO_INDEX_ + g_GameInside._CHIP_LIST_CURRENT_INDEX_ * sizeof(int));
            uintptr_t currentChipMemoAddr = g_GameInside._ArrayAddr_OF_CHIP_IN_MEMO_ + currentChipMemoIndex * sizeof(Chip);
            Chip currentChip = MEM<Chip>::ReadMemory(currentChipMemoAddr);
            std::cout << "输入新的强化等级 :" << std::endl;
            std::cin >> temp;
			MEM<uint32_t>::WriteMemory(currentChipMemoAddr + offsetof(Chip, EnhanceLv), temp);
            MEM<uint32_t>::WriteMemory(currentChipMemoAddr + offsetof(Chip, NameID), currentChip.NameID - currentChip.EnhanceLv + temp);
            std::cout << "输入新的占用插槽 :" << std::endl;
            std::cin >> temp;
			MEM<uint32_t>::WriteMemory(currentChipMemoAddr + offsetof(Chip, SlotOccupy), temp);
            system("pause");
            system("cls");
            break;
        }
        case 25:
        {
            uint32_t Lv = MEM<uint32_t>::ReadMemory(g_GameInside.PlayerEntity + PLAYER_LEVEL_BY_ENTITY);
            currentLvAttribute currentAttribute = MEM<currentLvAttribute>::ReadMemory(g_GameInside.PlayerEntity + AtrbtArray_BY_ENTITY + (Lv - 1) * sizeof(currentLvAttribute));
			std::cout << "当前等级升级需要经验总计 :" << currentAttribute.ExpNeeded << std::endl;
            std::cout << "当前基础HP :" << currentAttribute.baseHP << std::endl;
            std::cout << "当前基础ATK :" << currentAttribute.baseATK << std::endl;
			std::cout << "当前基础DEF :" << currentAttribute.baseDEF << std::endl;
			std::cout << "未知属性1 :" << currentAttribute.unkAtrbt << std::endl;
			std::cout << "未知属性2 (MAYBE CRITIC):" << currentAttribute.someof_flag << std::endl;
            system("pause");
            system("cls");
            break;
        }
        case 26:
        {
            auto Lv = MEM<uint32_t>::ReadMemory(g_GameInside.PlayerEntity + PLAYER_LEVEL_BY_ENTITY);
			auto currentAttribute = MEM<currentLvAttribute>::ReadMemory(g_GameInside.PlayerEntity + AtrbtArray_BY_ENTITY + (Lv - 1) * sizeof(currentLvAttribute));
            std::cout << "Input New baseHP :" << std::endl;
			std::cin >> currentAttribute.baseHP;
			std::cout << "Input New baseATK :" << std::endl;
			std::cin >> currentAttribute.baseATK;
			std::cout << "Input New baseDEF :" << std::endl;
			std::cin >> currentAttribute.baseDEF;
			std::cout << "Input New unkAtrbt :" << std::endl;
			std::cin >> currentAttribute.unkAtrbt;
			std::cout << "Input New someof_flag(MAYBE CRITIC) :" << std::endl;
			std::cin >> currentAttribute.someof_flag;
			MEM<currentLvAttribute>::WriteMemory(g_GameInside.PlayerEntity + AtrbtArray_BY_ENTITY + (Lv - 1) * sizeof(currentLvAttribute), currentAttribute);
            system("pause");
            system("cls");
            break;
        }
        default:
           {
            std::cout << "Invalid" << std::endl;
            system("pause");
            system("cls");
            break;
            }
        }
    }
EXIT:
    return 0;
 
}

//int main() 
//{
//    auto now = std::chrono::high_resolution_clock::now();
//	auto time_t = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
//
//}
