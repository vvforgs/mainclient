#pragma once

#include <cstdint>
#include <string>
#include <cfloat>

typedef int D3DSHADEMODE;
typedef int D3DFILLMODE;

const int D3DSHADE_FLAT = 1;
const int D3DSHADE_GOURAUD = 2;
const int D3DFILL_POINT = 1;
const int D3DFILL_WIREFRAME = 2;
const int D3DFILL_SOLID = 3;

const int PATCH_TILE_SIZE = 8;
const float TILE_SIZE = 4.0f;
const int MAX_LOD_LEVEL = 10;
const int MIN_LOD_LEVEL = 0;
const int MAX_PATCH_LEVEL = 3;
const int PATCH_PIXEL_SIZE = 32;
const int UNITUV = 32;
const int LIGHTMAP_TEX_SIZE = 16;
const int TILE_PIXEL_SIZE = 128;
const int COLORMAPTEX_SIZE = 128;
const int DISTANCE_TABLE_SIZE = 64;
const int MAX_GRASS = 8;
const int MAX_TERRAIN_SOUND_EFFECT = 4;

enum { DIR_LT = 0, DIR_CT = 1, DIR_RT = 2,
		DIR_LM = 3, DIR_CM = 4, DIR_RM = 5,
		DIR_LB = 6, DIR_CB = 7, DIR_RB = 8,
		DIR_WARP = 9 }; 

typedef struct __MapData
{
	float		fHeight;
	uint32_t	bIsTileFull	: 1;
	uint32_t	Tex1Dir		: 5;
	uint32_t	Tex2Dir		: 5;
	uint32_t	Tex1Idx		: 10;
	uint32_t	Tex2Idx		: 10;
	
	__MapData()
	{
		bIsTileFull = true;
		fHeight = FLT_MIN;
		Tex1Idx = 1023;
		Tex1Dir = 0;
		Tex2Idx = 1023;
		Tex2Dir = 0;
	}
} MAPDATA, *LPMAPDATA;

typedef struct __FanInfo
{
	int		NumFace;
	int		NumVertex;
} FANINFO, *LPFANINFO;

typedef struct __TerrainTileTexInfo
{
	class CN3Texture* pTex;
	float u;
	float v;
	
	__TerrainTileTexInfo()
	{
		pTex = nullptr;
		u = v = 0.0f;
	}
} TERRAINTILETEXINFO, *LPTERRAINTILETEXINFO;

typedef struct __TerrainBGMInfo
{
	std::string szBGM[MAX_TERRAIN_SOUND_EFFECT];
	float		fBGMRegenTime[MAX_TERRAIN_SOUND_EFFECT];
	std::string szBGE[MAX_TERRAIN_SOUND_EFFECT];
	float		fBGERegenTime[MAX_TERRAIN_SOUND_EFFECT];

	__TerrainBGMInfo()
	{
		for(int i=0;i<MAX_TERRAIN_SOUND_EFFECT;i++)
		{
			szBGM[i] = "";
			fBGMRegenTime[i] = 0.0f;
			szBGE[i] = "";
			fBGERegenTime[i] = 0.0f;
		}
	}
} TERRAINBGMINFO, *LPTERRAINBGMINFO;

#include <list>
typedef std::list<FANINFO> FanInfoList;
typedef FanInfoList::iterator FIIt;

#include <map>
typedef std::map<uint32_t,class CN3Texture*> stlMap_N3Tex;
typedef stlMap_N3Tex::iterator stlMap_N3TexIt;
typedef stlMap_N3Tex::value_type stlMap_N3TexValue;
