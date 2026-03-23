#pragma once

#include <string>
#include <cstdint>

struct __TABLE_TEXTS
{
    int32_t id;
    std::string szText;
    std::string szTextEng;
};

struct __TABLE_ZONE
{
    int32_t id;
    std::string szName;
    std::string szTerrainFN;
    std::string szColorMapFN;
    std::string szLightMapFN;
    std::string szObjectPostDataFN;
    std::string szSkySetting;
    int32_t iFixedSundDirection;
    int32_t iZoneFlags;
};

struct __TABLE_UI_RESRC
{
    int32_t id;
    std::string szUIFN;
};

struct __TABLE_ITEM_BASIC
{
    uint32_t dwID;
    int32_t id;
    std::string szName;
    uint8_t byClass;
    uint8_t byType;
    uint8_t byRace;
    uint8_t byLevel;
    int32_t iClass;
    int32_t iType;
    int32_t iWeight;
    int32_t iDamage;
    int32_t iDefense;
    int32_t iPrice;
    int32_t iRace;
    int32_t iLevel;
    int32_t iDurability;
    int32_t iStackSize;
    int32_t iIconID;
    std::string szIconFN;
    std::string szModelFN;
};

struct __TABLE_ITEM_EXT
{
    int32_t id;
    int32_t iBasicID;
    int32_t iDamage;
    int32_t iDefense;
    int32_t iWeight;
    int32_t iDurability;
    int32_t iPrice;
    int32_t iStackSize;
};

struct __TABLE_PLAYER_LOOKS
{
    uint32_t dwID;
    int32_t id;
    std::string szModelFN;
    std::string szIconFN;
};

struct __TABLE_UPC_SKILL
{
    int32_t id;
    std::string szName;
    int32_t iType;
    int32_t iClass;
    int32_t iLevel;
    int32_t iMP;
    int32_t iCooldown;
    int32_t iRange;
    int32_t iDamage;
    std::string szIconFN;
    std::string szFXFN;
};

struct __TABLE_EXCHANGE_QUEST
{
    int32_t id;
    int32_t iItemID;
    int32_t iCount;
    int32_t iRewardID;
    int32_t iRewardCount;
};

struct __TABLE_FX
{
    int32_t id;
    std::string szName;
    std::string szFXFN;
};

struct __TABLE_QUEST_MENU
{
    int32_t id;
    std::string szMenuText;
};

struct __TABLE_QUEST_TALK
{
    int32_t id;
    std::string szTalkText;
};
