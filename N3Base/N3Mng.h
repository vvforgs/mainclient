#pragma once

#include "LogWriter.h"
#include <map>
#include <string>

class CN3Base;

template <class T> class CN3Mng : public CN3Base
{
protected:
    typedef std::map<std::string, T*> ItMapType;
    typedef typename std::map<std::string, T*>::iterator ItMap;
    typedef typename std::map<std::string, T*>::value_type ValType;
    
    std::map<std::string, T*> m_Datas;

public:
    void Release()
    {
        ItMap it = m_Datas.begin();
        while(it != m_Datas.end())
        {
            T* pData = it->second;
            if (pData) delete pData;
            it = m_Datas.erase(it);
        }
    }

    int Count() { return m_Datas.size(); }
    
    T* Add(const std::string& szKey)
    {
        T* pData = nullptr;
        
        ItMap it = m_Datas.find(szKey);
        if(it == m_Datas.end())
        {
            pData = new T();
            m_Datas.insert(ValType(szKey, pData));
            CLogWriter::Write("Added: %s", szKey.c_str());
        }
        else
        {
            pData = it->second;
            CLogWriter::Write("Found: %s", szKey.c_str());
        }
        
        return pData;
    }
    
    T* Get(const std::string& szKey)
    {
        ItMap it = m_Datas.find(szKey);
        if(it == m_Datas.end())
        {
            CLogWriter::Write("Not Found: %s", szKey.c_str());
            return nullptr;
        }
        
        return it->second;
    }
    
    T* Get(const std::string& szKey, bool bKeep)
    {
        return Get(szKey);
    }
    
    T* Get(const std::string& szKey, bool bKeep, int iLOD)
    {
        return Get(szKey);
    }
    
    bool Delete(const std::string& szKey)
    {
        ItMap it = m_Datas.find(szKey);
        if(it == m_Datas.end())
        {
            CLogWriter::Write("Delete Failed: %s", szKey.c_str());
            return false;
        }
        
        T* pData = it->second;
        if(pData) delete pData;
        m_Datas.erase(it);
        
        CLogWriter::Write("Deleted: %s", szKey.c_str());
        return true;
    }

    bool Delete(T** ppData)
    {
        if (nullptr == ppData || nullptr == *ppData) return false;
        
        T* pData = *ppData;
        const std::string& szKey = pData->FileName();
        
        ItMap it = m_Datas.find(szKey);
        if (it == m_Datas.end())
        {
            delete pData;
            *ppData = nullptr;
            return false;
        }
        
        m_Datas.erase(it);
        delete pData;
        *ppData = nullptr;
        
        CLogWriter::Write("Deleted: %s", szKey.c_str());
        return true;
    }

    CN3Mng() {}
    virtual ~CN3Mng() { Release(); }
};
