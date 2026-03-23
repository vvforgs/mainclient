#pragma once

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <d3d11.h>
#include <dxgi.h>
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <DirectXColors.h>
#include <d3dcompiler.h>
#include <mmreg.h>
#include <mmeapi.h>
#include <dsound.h>

using namespace DirectX;
using namespace DirectX::PackedVector;

#include <string>
#include <vector>
#include <map>
#include <list>
#include <algorithm>
#include <memory>

#ifndef D3DCOLOR_ARGB
#define D3DCOLOR_ARGB(a,r,g,b) ((D3DCOLOR)((((a)&0xff)<<24)|(((r)&0xff)<<16)|(((g)&0xff)<<8)|((b)&0xff)))
#endif

#ifndef D3DCOLOR_RGBA
#define D3DCOLOR_RGBA(r,g,b,a) D3DCOLOR_ARGB(a,r,g,b)
#endif

#ifndef D3DCOLOR_XRGB
#define D3DCOLOR_XRGB(r,g,b)   D3DCOLOR_ARGB(0xff,r,g,b)
#endif

#ifndef D3DCOLOR_COLORVALUE
#define D3DCOLOR_COLORVALUE(r,g,b,a) D3DCOLOR_ARGB((uint32_t)(a*255.0f),(uint32_t)(r*255.0f),(uint32_t)(g*255.0f),(uint32_t)(b*255.0f))
#endif

#include "My_3DStruct.h"
#include "N3Base.h"
#include "My_Macro.h"
