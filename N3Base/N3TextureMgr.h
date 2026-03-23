#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <map>
#include <string>

class CN3TextureMgr : public CN3Base
{
protected:
    std::map<std::string, ID3D11ShaderResourceView*> m_Textures;

public:
    void Release() override
    {
        for(auto& texture : m_Textures)
        {
            if(texture.second) texture.second->Release();
        }
        m_Textures.clear();
    }

    CN3TextureMgr() {}
    virtual ~CN3TextureMgr() { Release(); }
};
