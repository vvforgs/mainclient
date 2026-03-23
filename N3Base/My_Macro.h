#pragma once

#include <cassert>

#define __ASSERT(expr) assert(expr)

#define SAFE_RELEASE(p) { if(p) { (p)->Release(); (p) = nullptr; } }
#define SAFE_DELETE(p) { if(p) { delete (p); (p) = nullptr; } }
#define SAFE_DELETE_ARRAY(p) { if(p) { delete[] (p); (p) = nullptr; } }

#define HR(x) { HRESULT hr = (x); if(FAILED(hr)) { return hr; } }

#define D3DFVF_CUSTOMVERTEX (D3DFVF_XYZ | D3DFVF_NORMAL | D3DFVF_TEX1)
#define D3DFVF_TRANSFORMED_CUSTOMVERTEX (D3DFVF_XYZRHW | D3DFVF_TEX1)
#define D3DFVF_TRANSFORMED_CUSTOMVERTEX2 (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1)
#define D3DFVF_TRANSFORMED_CUSTOMVERTEX3 (D3DFVF_XYZRHW | D3DFVF_DIFFUSE)

#define D3DTSS_COLOROP 1
#define D3DTSS_COLORARG1 2
#define D3DTSS_COLORARG2 3
#define D3DTSS_ALPHAOP 4
#define D3DTSS_ALPHAARG1 5
#define D3DTSS_ALPHAARG2 6

#define D3DTOP_MODULATE 2
#define D3DTOP_SELECTARG1 1
#define D3DTA_TEXTURE 1
#define D3DTA_DIFFUSE 2
#define D3DTA_CURRENT 3

#define D3DTS_WORLD 0
#define D3DTS_VIEW 1
#define D3DTS_PROJECTION 2

#define D3DBLEND_ONE 2
#define D3DBLEND_SRCALPHA 5
#define D3DBLEND_INVSRCALPHA 6

#define D3DZB_TRUE 1
#define D3DZB_FALSE 0

#define D3DCULL_NONE 1
#define D3DCULL_CW 2
#define D3DCULL_CCW 3

#define D3D11_PRIMITIVE_TOPOLOGY_TRIANGLEFAN D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST

#define RF_NOTHING 0
#define RF_ALPHABLENDING 1
#define RF_NOTUSEFOG 2
#define RF_DOUBLESIDED 4
#define RF_DIFFUSEALPHA 8
#define RF_NOTUSELIGHT 16
#define RF_NOTZWRITE 32
#define RF_NOTZBUFFER 64
#define RF_POINTSAMPLING 128
#define RF_UV_CLAMP 256

#define OBJ_BASE                  0x00000001
#define OBJ_CAMERA                0x00000002
#define OBJ_LIGHT                 0x00000004
#define OBJ_TRANSFORM             0x00000008
#define OBJ_TRANSFORM_COLLISION   0x00000010
#define OBJ_TEXTURE               0x00000020
#define OBJ_MESH_VECTOR3          0x00000040
#define OBJ_MESH_INDEXED          0x00000080
#define OBJ_MESH_PROGRESSIVE      0x00000100
#define OBJ_JOINT                 0x00000200
#define OBJ_SKIN                  0x00000400
#define OBJ_ANIM_CONTROL          0x00000800
#define OBJ_SHAPE_PART            0x00001000
#define OBJ_SHAPE                 0x00002000
#define OBJ_SHAPE_EXTRA           0x00004000
#define OBJ_CHARACTER_PART_SKINS  0x00008000
#define OBJ_CHARACTER_PART        0x00010000
#define OBJ_CHARACTER_PLUG        0x00020000
#define OBJ_CHARACTER             0x00040000
#define OBJ_SCENE                 0x00080000
#define OBJ_EFFECT                0x00100000
#define OBJ_FX_PLUG_PART          0x00200000
#define OBJ_FX_PLUG               0x00400000
#define OBJ_BASE_FILEACCESS       0x00800000

#define DEGREE_TO_RADIAN(degree) ((degree) * (3.141592654f / 180.0f))
#define RADIAN_TO_DEGREE(radian) ((radian) * (180.0f / 3.141592654f))
#define T_Abs(x) ((x) < 0 ? -(x) : (x))
