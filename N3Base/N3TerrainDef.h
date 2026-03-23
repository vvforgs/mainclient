#pragma once

#include <list>
#include <float.h>
#include <cstdint>

#include "N3Base.h"

constexpr int PATCH_TILE_SIZE          = 8;
constexpr int TILE_SIZE                = 4;
constexpr int MAX_LOD_LEVEL            = 10;
constexpr int MIN_LOD_LEVEL            = 0;
constexpr int MAX_PATCH_LEVEL          = 3;
constexpr int PATCH_PIXEL_SIZE         = 32;
constexpr int UNITUV                   = 32;
constexpr int LIGHTMAP_TEX_SIZE        = 16;
constexpr int TILE_PIXEL_SIZE          = 128;
constexpr int COLORMAPTEX_SIZE         = 128;
constexpr int DISTANCE_TABLE_SIZE      = 64;
constexpr int MAX_GRASS                = 8;
constexpr int MAX_TERRAIN_SOUND_EFFECT = 4;

enum {
	DIR_LT   = 0, DIR_CT = 1, DIR_RT = 2,
	DIR_LM   = 3, DIR_CM = 4, DIR_RM = 5,
	DIR_LB   = 6, DIR_CB = 7, DIR_RB = 8,
	DIR_WARP = 9
};

typedef struct __MapData {
	float fHeight;

	uint32_t bIsTileFull : 1;
	uint32_t Tex1Dir     : 5;
	uint32_t Tex2Dir     : 5;
	uint32_t Tex1Idx     : 10;
	uint32_t Tex2Idx     : 10;

	__MapData(void) {
		fHeight     = FLT_MIN;

		bIsTileFull = true;
		Tex1Dir     = 0;
		Tex2Dir     = 0;
		Tex1Idx     = 1023;
		Tex2Idx     = 1023;
	}
} MAPDATA, *LPMAPDATA;

typedef struct __FanInfo {
	int NumFace;
	int NumVertex;
} FANINFO, *LPFANINFO;

typedef std::list<FANINFO> FanInfoList;
typedef FanInfoList::iterator FIIt;
