#pragma once
#include "stdafx.h"

                    /*player entity*/
#define             PLAYER_ENTITY_1                             0x01020948
#define             PLAYER_ENTITY_2                             0x01020950
#define             PLAYER_ENTITY_3                             0x01020BE0
                    /*player attribute*/
#define             PLAYER_LEVEL_BY_ENTITY                      0x000014BC
#define             AtrbtArray_BY_ENTITY                        0x00002078+0x20
#define             LvMax                                       0x00002078+0xAF4
#define             PLAYER_HP_BY_ENTITY                         0x00010668
#define             HACKING_HP_BY_ENTITY                        0x000128EC
#define             MOVE_SPEED_UP_LAST_TIME                     0x000170F8
#define             MOVE_SPEED_UP_RATE                          0x0001713C
#define             EXPIERIENCE                                 0x01494670
#define             MONEY                                       0x0148C4C0
                    /*About Chip*/                              
#define             CHIP_MANAGER_ADDR                           0x00F6CAE0
#define             CHIP_LIST_TOP_INDEX                         0x00F6CAE0+0x18
#define             CHIP_LIST_CURRENT_INDEX                     0x00F6CAE0+0x38
#define             CHIP_LIST_CURRENTPAGE_TOTAL_COUNT           0x00F6CAE0+0xE0
#define             ArrayAddr_OF_LIST_INDEX_2_MEMO_INDEX        0x00F6CAE0+0xF4
#define             ptr2ArrayAddr_OF_CHIP_IN_MEMO               0x00F5D0C0
#define             FIXED_CHIPENTITY_OFFSET_BY_ARRAY            0x1F54
#define             CHIP_SLOT_OCUPIED_COUNT                     0x00F5D0E0
#define             CHIP_SLOT_CAPACITY                          0x00F6D224
#define             CHIP_SLOT_EXTENSION_1                       0x00CE8FE0
#define             CHIP_SLOT_EXTENSION_2                       0x00CE8FE4
#define             CHIP_SLOT_EXTENSION_3                       0x00CE8FE8
#define             CHIP_SLOT_EXTENSION_4                       0x00CE8FEC
                    /*About Weapon*/                            
#define             ArrayAddr_OF_EQUIPED_WEAPONID               0x00F6C858
#define             WEAPON_SPECIFIC_INFO_ADDR                   0x0124DEB0
#define             ArrayAddr_OF_WEAPONID2WEAPONKEYFLAG         0x013B9030
#define             WEAPON_TOTAL_COUNT                          0x013C92F0
#define             WEAPON_BRIEF_ARRAY_ADDR                     0x0148C4C0+0x1804
                    /*About Item*/                              
#define             UNK_ADDR_0                                  0x00F6B960
#define             CURRENT_ITEM_LIST_INDEX                     0x00F6B960+0x10
#define             ITEM_TOTAL_COUNT                            0x00F6B960+0x3C+0x720
#define             ArrayAddr_OF_ITEM_LIST_INDEX_TO_MEMO_INDEX  0x00F6B960+0x3C
#define             ArrayAddr_OF_ITEM_LIST_INDEX_TO_ITEM_ID     0x00F6B960+0x760
#define             ArrayAddr_OF_ITEM_IN_MEMO                   0x0148C4C4
                                                                
                    /*关于无敌标志位*/                          
#define             IS_INVINCIBLE_FLAG                          0x01029845
                    /*CODE CAVE ADDRESS*/                       
#define             CODE_CAVE_ADDR                              0x018F6200
                    /*冷却时间写入相关指令地址*/                
#define             SKILL_COOL_DOWN_HOOK_ADDR                   0x0052A317
                    /*二段跳比较相关指令地址*/                  
#define             DOUBLE_JUMP_HOOK_ADDR_1                     0x0047E258
#define             DOUBLE_JUMP_HOOK_ADDR_2                     0x00519ADF
                    /*对机械生命体造成伤害的血量写入相关指令*/  
#define             MANUAL_DAMAGE_RATE_HOOK_ADDR                0x0066D478
#define             MANUAL_DAMAGE_RATE_RET_ADDR                 0x0066D47E
                    /*内存中获取武器升级所需材料相关指令*/      
#define             WEAPON_LEVELUP_NO_COST_HOOK_ADDR            0x007DFAB2
#define             WEAPON_LEVELUP_NO_COST_RET_ADDR             0x007DFABA
                    /*内存中获取芯片占用插槽数量相关指令*/      
#define             CHIP_COST_LEAST_HOOK_ADDR                   0x007E7E97
#define             CHIP_COST_LEAST_RET_ADDR                    0x007E7E9E
                    /*内存中获取POD升级所需材料相关指令*/       
#define             POD_LEVEL_UP_NO_COST_HOOK_ADDR              0x007DF922
#define             POD_LEVEL_UP_NO_COST_RET_ADDR               0x007DF92A
                    /*钓鱼call指令地址*/                        
#define             FISH_RELOC_ADDR                             0x006C3AEB
#define             FISH_CAVE_ADDR                              0x00628D08
