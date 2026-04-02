#include "stdafx.h"

GameInside::GameInside() :
    GameImageBase(0),
    
    PlayerEntity(0),
    
    _ArrayAddr_OF_ITEM_LIST_INDEX_TO_MEMO_INDEX_(0),
    _ArrayAddr_OF_ITEM_LIST_INDEX_TO_ITEM_ID_(0),
    _ArrayAddr_OF_ITEM_IN_MEMO_(0),
    _ITEM_TOTAL_COUNT_(0),
    _CURRENT_ITEM_LIST_INDEX_(0),

    _CHIP_LIST_CURRENT_INDEX_(0),
    _CHIP_LIST_CURRENTPAGE_TOTAL_COUNT_(0),
    _ArrayAddr_OF_LIST_INDEX_2_MEMO_INDEX_(0),
    _ArrayAddr_OF_CHIP_IN_MEMO_(0)
{
}

bool GameInside::Initialize(uintptr_t imageBase)
{
    if (imageBase == 0)
        return false;

    GameImageBase = imageBase;
    //初始化道具相关地址
    _ArrayAddr_OF_ITEM_LIST_INDEX_TO_MEMO_INDEX_ = GameImageBase + ArrayAddr_OF_ITEM_LIST_INDEX_TO_MEMO_INDEX;
    _ArrayAddr_OF_ITEM_LIST_INDEX_TO_ITEM_ID_ = GameImageBase + ArrayAddr_OF_ITEM_LIST_INDEX_TO_ITEM_ID;
	_ArrayAddr_OF_ITEM_IN_MEMO_ = GameImageBase + ArrayAddr_OF_ITEM_IN_MEMO;
    //初始化芯片相关地址
    _ArrayAddr_OF_LIST_INDEX_2_MEMO_INDEX_ = GameImageBase + ArrayAddr_OF_LIST_INDEX_2_MEMO_INDEX;
	_ArrayAddr_OF_CHIP_IN_MEMO_ = MEM<uintptr_t>::ReadMemory(GameImageBase + ptr2ArrayAddr_OF_CHIP_IN_MEMO) + FIXED_CHIPENTITY_OFFSET_BY_ARRAY;
    
    RefreshData();

    return true;
}

void GameInside::RefreshData()
{
        // 玩家对象
        PlayerEntity = MEM<uintptr_t>::ReadMemory(GameImageBase + PLAYER_ENTITY_1);
        // 道具列表相关
        _ITEM_TOTAL_COUNT_ = MEM<int>::ReadMemory(GameImageBase + ITEM_TOTAL_COUNT);
        _CURRENT_ITEM_LIST_INDEX_ = MEM<int>::ReadMemory(GameImageBase + CURRENT_ITEM_LIST_INDEX);
		//芯片列表相关
        _CHIP_LIST_CURRENT_INDEX_ = MEM<int>::ReadMemory(GameImageBase + CHIP_LIST_CURRENT_INDEX);
        _CHIP_LIST_CURRENTPAGE_TOTAL_COUNT_ = MEM<int>::ReadMemory(GameImageBase + CHIP_LIST_CURRENTPAGE_TOTAL_COUNT);
        //输出信息
        std::cout << "PlayerEntity = 0x" << std::hex << PlayerEntity << std::dec << std::endl;
        std::cout << "ITEM_TOTAL_COUNT = " << _ITEM_TOTAL_COUNT_ << std::endl;
        std::cout << "CURRENT_ITEM_LIST_INDEX = " << _CURRENT_ITEM_LIST_INDEX_ << std::endl;
        std::cout << "CHIP_LIST_CURRENTPAGE_TOTAL_COUNT = " << _CHIP_LIST_CURRENTPAGE_TOTAL_COUNT_ << std::endl;
        std::cout << "CHIP_LIST_CURRENT_INDEX = " << _CHIP_LIST_CURRENT_INDEX_ << std::endl;
}

uint32_t GameInside::ReadItemIdByIndex(int listIndex)
{
        uintptr_t address = _ArrayAddr_OF_ITEM_LIST_INDEX_TO_ITEM_ID_ + (listIndex * sizeof(uint32_t));
        return MEM<uint32_t>::ReadMemory(address);
}

uint32_t GameInside::ReadMemoIndexByIndex(int listIndex)
{
        uintptr_t address = _ArrayAddr_OF_ITEM_LIST_INDEX_TO_MEMO_INDEX_ + (listIndex * sizeof(uint32_t));
        return MEM<uint32_t>::ReadMemory(address);
}

ItemInfo GameInside::ReadItemInfoByMemoIndex(int memoIndex)
{
        uintptr_t address = _ArrayAddr_OF_ITEM_IN_MEMO_ + (memoIndex * sizeof(ItemInfo));
        return MEM<ItemInfo>::ReadMemory(address);
}

