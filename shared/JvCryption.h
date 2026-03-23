#pragma once

#include <cstdint>
#include <vector>
#include <string>

class CJvCryption
{
public:
    CJvCryption() {}
    ~CJvCryption() {}

    void Init() {}
    void Encrypt(uint8_t* pData, size_t len) {}
    void Decrypt(uint8_t* pData, size_t len) {}
    void SetPublicKey(int64_t key) {}
    void SetPublicKey(const uint8_t* pKey, size_t len) {}
    void SetPublicKey(const std::string& key) {}
};
