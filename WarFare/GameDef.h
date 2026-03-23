#ifndef __GAME_DEF_H_
#define __GAME_DEF_H_

#include <string>
#include <cstdint>

#ifndef ASSERT
#if defined(_DEBUG)
#define ASSERT assert
#include <assert.h>
#else
#define ASSERT
struct __InfoPartyOrForce
{
    int iID;
    std::string szID;
    int iLevel;
    e_Class eClass;
    int iHP;
    int iHPMax;
    int iMP;
    int iMPMax;
    bool bLeader;
    bool bSuffer;
    e_PartyStatus eStatus;
    
    __InfoPartyOrForce()
    {
        iID = 0;
        szID.clear();
        iLevel = 0;
        eClass = CLASS_UNKNOWN;
        iHP = 0;
        iHPMax = 0;
        iMP = 0;
        iMPMax = 0;
        bLeader = false;
        bSuffer = false;
        eStatus = PARTY_STATUS_NORMAL;
    }
};

constexpr int MAX_PARTY_OR_FORCE = 8;

enum e_PartyStatus
{
    PARTY_STATUS_NORMAL = 0,
    PARTY_STATUS_POISONED = 1,
    PARTY_STATUS_CURSED = 2,
    PARTY_STATUS_DISEASED = 3,
    PARTY_STATUS_STUNNED = 4,
    PARTY_STATUS_SLEEPING = 5,
    PARTY_STATUS_SLOWED = 6,
};

#endif
#endif

constexpr int CURRENT_VERSION = 1298;

constexpr float PACKET_INTERVAL_MOVE = 1.5f;
constexpr float PACKET_INTERVAL_ROTATE = 4.0f;
constexpr float PACKET_INTERVAL_REQUEST_TARGET_HP = 2.0f;

#define N3_FORMAT_VER_1068 0x00000001
#define N3_FORMAT_VER_1298 0x00000002

enum e_ExitType
{
	EXIT_TYPE_NONE = 0,
	EXIT_TYPE_CHR_SELECT = 1,
	EXIT_TYPE_QUIT = 2,
};

constexpr int EXIT_TIME_AFTER_BATTLE = 10;

enum ZoneFlags
{
	ZF_TRADE_OTHER_NATION = (1 << 0),
	ZF_TALK_OTHER_NATION = (1 << 1),
	ZF_ATTACK_OTHER_NATION = (1 << 2),
	ZF_ATTACK_SAME_NATION = (1 << 3),
	ZF_FRIENDLY_NPCS = (1 << 4),
	ZF_ENEMY_NPCS = (1 << 5),
};

enum e_Nation
{
	NATION_UNKNOWN = 0,
	NATION_KARUS = 1,
	NATION_ELMORAD = 2,
};

enum e_Race
{
	RACE_UNKNOWN = 0,
	RACE_KARUS = 1,
	RACE_ELMORAD = 2,
};

enum e_Class
{
	CLASS_UNKNOWN = 0,
	CLASS_WARRIOR = 1,
	CLASS_ROGUE = 2,
	CLASS_MAGE = 3,
	CLASS_PRIEST = 4,
};

enum e_Class_Represent
{
	CLASS_REP_UNKNOWN = 0,
	CLASS_REP_WARRIOR = 1,
	CLASS_REP_ROGUE = 2,
	CLASS_REP_MAGE = 3,
	CLASS_REP_PRIEST = 4,
};

enum e_ItemAttrib
{
	ITEM_ATTRIB_NONE = 0,
	ITEM_ATTRIB_FIRE = 1,
	ITEM_ATTRIB_ICE = 2,
	ITEM_ATTRIB_LIGHTNING = 3,
	ITEM_ATTRIB_POISON = 4,
};

enum e_ItemClass
{
	ITEM_CLASS_UNKNOWN = 0,
	ITEM_CLASS_WEAPON = 1,
	ITEM_CLASS_ARMOR = 2,
	ITEM_CLASS_POTION = 3,
	ITEM_CLASS_SCROLL = 4,
	ITEM_CLASS_ETC = 5,
};

enum e_ItemType
{
	ITEM_TYPE_UNKNOWN = 0,
	ITEM_TYPE_DAGGER = 1,
	ITEM_TYPE_SWORD = 2,
	ITEM_TYPE_AXE = 3,
	ITEM_TYPE_MACE = 4,
	ITEM_TYPE_SPEAR = 5,
	ITEM_TYPE_BOW = 6,
	ITEM_TYPE_STAFF = 7,
	ITEM_TYPE_SHIELD = 8,
	ITEM_TYPE_HELMET = 11,
	ITEM_TYPE_ARMOR = 12,
	ITEM_TYPE_PANTS = 13,
	ITEM_TYPE_BOOTS = 14,
	ITEM_TYPE_GLOVES = 15,
};

enum e_PartPosition
{
	PART_POS_HEAD = 0,
	PART_POS_BODY = 1,
	PART_POS_LEGS = 2,
	PART_POS_FEET = 3,
	PART_POS_HANDS = 4,
	PART_POS_COUNT = 5,
};

enum e_PlugPosition
{
	PLUG_POS_RIGHTHAND = 0,
	PLUG_POS_LEFTHAND = 1,
	PLUG_POS_BACK = 2,
	PLUG_POS_COUNT = 3,
};

enum e_KnightsDuty
{
	KNIGHTS_DUTY_UNKNOWN = 0,
	KNIGHTS_DUTY_CHIEF = 1,
	KNIGHTS_DUTY_VICECHIEF = 2,
	KNIGHTS_DUTY_PUNISH = 3,
	KNIGHTS_DUTY_MEMBER = 4,
};

enum e_Behavior
{
	BEHAVIOR_NONE = 0,
	BEHAVIOR_NOTHING = 0,
	BEHAVIOR_IDLE = 1,
	BEHAVIOR_WALK = 2,
	BEHAVIOR_RUN = 3,
	BEHAVIOR_ATTACK = 4,
	BEHAVIOR_DEAD = 5,
	BEHAVIOR_SIT = 6,
};

enum e_Cursor
{
	CURSOR_DEFAULT = 0,
	CURSOR_ATTACK = 1,
	CURSOR_TALK = 2,
	CURSOR_PICKUP = 3,
	CURSOR_DOOR = 4,
	CURSOR_REPAIR = 5,
};

enum e_MoveDirection
{
	MOVE_DIR_NONE = 0,
	MOVE_DIR_FORWARD = 1,
	MOVE_DIR_BACKWARD = 2,
	MOVE_DIR_LEFT = 3,
	MOVE_DIR_RIGHT = 4,
};

enum e_ItemSlot
{
	ITEM_SLOT_HEAD = 0,
	ITEM_SLOT_BODY = 1,
	ITEM_SLOT_LEGS = 2,
	ITEM_SLOT_FEET = 3,
	ITEM_SLOT_HANDS = 4,
	ITEM_SLOT_RIGHTHAND = 5,
	ITEM_SLOT_LEFTHAND = 6,
	ITEM_SLOT_COUNT = 7,
};

enum e_Ani
{
	ANI_STAND = 0,
	ANI_WALK = 1,
	ANI_RUN = 2,
	ANI_ATTACK = 3,
	ANI_STRUCK = 4,
	ANI_GUARD = 5,
	ANI_DYING = 6,
	ANI_SPELL_MAGIC = 7,
	ANI_SIT = 8,
	ANI_COUNT = 9,
};

enum e_StateAction
{
	PSA_STAND = 0,
	PSA_ATTACK = 1,
	PSA_STRUCK = 2,
	PSA_GUARD = 3,
	PSA_DYING = 4,
	PSA_DEATH = 5,
	PSA_SIT = 6,
	PSA_SPELL_MAGIC = 7,
};

enum e_StateMove
{
	PSM_STOP = 0,
	PSM_WALK = 1,
	PSM_RUN = 2,
	PSM_WALK_BACKWARD = 3,
};

enum e_StateDying
{
	PSD_STANDING = 0,
	PSD_FALLING = 1,
	PSD_FALLEN = 2,
};

enum e_PlayerType
{
	PLAYER_TYPE_UNKNOWN = 0,
	PLAYER_TYPE_MYSELF = 1,
	PLAYER_TYPE_OTHER = 2,
	PLAYER_TYPE_NPC = 3,
};

constexpr int MAX_ITEM_INVENTORY = 28;
constexpr int MAX_ITEM_TRADE_PAGE = 12;
constexpr int MAX_ITEM_TRADE = 24;
constexpr int MAX_ITEM_EXTENSION = 10;

enum ZoneType
{
	ZONE_TYPE_NORMAL = 0,
	ZONE_TYPE_WAR = 1,
	ZONE_TYPE_DUNGEON = 2,
};

enum ZoneAbilityEnum
{
	ZoneAbilityNeutral = 0,
	ZoneAbilityWarZone = 1,
};

typedef int ZoneAbilityType;

constexpr int ZF_WAR_ZONE = 0x0001;
constexpr int ZF_CLAN_UPDATE = 0x0002;

constexpr int ID_SOUND_ITEM_ETC_IN_INVENTORY = 100;
constexpr int ID_SOUND_ITEM_WEAPON_IN_INVENTORY = 101;
constexpr int ID_SOUND_ITEM_ARMOR_IN_INVENTORY = 102;
constexpr int ID_SOUND_GOLD_IN_INVENTORY = 103;
constexpr int ID_SOUND_ITEM_IN_REPAIR = 104;

enum e_PartyStatus
{
	PARTY_STATUS_NORMAL = 0,
	PARTY_STATUS_POISONED = 1,
	PARTY_STATUS_CURSED = 2,
	PARTY_STATUS_DISEASED = 3,
	PARTY_STATUS_STUNNED = 4,
	PARTY_STATUS_SLEEPING = 5,
	PARTY_STATUS_SLOWED = 6,
};

constexpr int MAX_PARTY_OR_FORCE = 8;

struct __InfoPartyOrForce
{
	int iID;
	std::string szID;
	int iLevel;
	e_Class eClass;
	int iHP;
	int iHPMax;
	int iMP;
	int iMPMax;
	bool bLeader;
	bool bSuffer;
	e_PartyStatus eStatus;

	__InfoPartyOrForce()
	{
		iID = 0;
		szID.clear();
		iLevel = 0;
		eClass = CLASS_UNKNOWN;
		iHP = 0;
		iHPMax = 0;
		iMP = 0;
		iMPMax = 0;
		bLeader = false;
		bSuffer = false;
		eStatus = PARTY_STATUS_NORMAL;
	}
};

#endif
