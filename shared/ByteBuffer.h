#pragma once

#include <vector>
#include <cstring>
#include <cstdint>

#define INLINE inline

class ByteBuffer
{
public:
    std::vector<uint8_t> _storage;
    size_t _rpos;
    size_t _wpos;

    ByteBuffer() : _rpos(0), _wpos(0) {}
    ByteBuffer(size_t res) : _rpos(0), _wpos(0) { _storage.reserve(res); }
    ByteBuffer(const ByteBuffer& buf) : _storage(buf._storage), _rpos(buf._rpos), _wpos(buf._wpos) {}

    void clear() {
        _storage.clear();
        _rpos = _wpos = 0;
    }

    void reserve(size_t res) {
        _storage.reserve(res);
    }

    size_t size() const { return _storage.size(); }
    bool empty() const { return _storage.empty(); }

    void append(const void* src, size_t cnt) {
        if (!src || !cnt) return;
        size_t oldSize = _storage.size();
        _storage.resize(oldSize + cnt);
        memcpy(&_storage[oldSize], src, cnt);
        _wpos += cnt;
    }

    void put(size_t pos, const void* src, size_t cnt) {
        if (pos + cnt > _storage.size()) return;
        memcpy(&_storage[pos], src, cnt);
    }

    template<typename T>
    void append(T value) {
        append(&value, sizeof(value));
    }

    template<typename T>
    T read() {
        T r = read<T>(_rpos);
        _rpos += sizeof(T);
        return r;
    }

    template<typename T>
    T read(size_t pos) const {
        if (pos + sizeof(T) > _storage.size()) return T();
        T val;
        memcpy(&val, &_storage[pos], sizeof(T));
        return val;
    }

    ByteBuffer& operator<<(uint8_t value) { append<uint8_t>(value); return *this; }
    ByteBuffer& operator<<(uint16_t value) { append<uint16_t>(value); return *this; }
    ByteBuffer& operator<<(uint32_t value) { append<uint32_t>(value); return *this; }
    ByteBuffer& operator<<(uint64_t value) { append<uint64_t>(value); return *this; }
    ByteBuffer& operator<<(int8_t value) { append<int8_t>(value); return *this; }
    ByteBuffer& operator<<(int16_t value) { append<int16_t>(value); return *this; }
    ByteBuffer& operator<<(int32_t value) { append<int32_t>(value); return *this; }
    ByteBuffer& operator<<(int64_t value) { append<int64_t>(value); return *this; }
    ByteBuffer& operator<<(float value) { append<float>(value); return *this; }
    ByteBuffer& operator<<(double value) { append<double>(value); return *this; }

    ByteBuffer& operator>>(uint8_t& value) { value = read<uint8_t>(); return *this; }
    ByteBuffer& operator>>(uint16_t& value) { value = read<uint16_t>(); return *this; }
    ByteBuffer& operator>>(uint32_t& value) { value = read<uint32_t>(); return *this; }
    ByteBuffer& operator>>(uint64_t& value) { value = read<uint64_t>(); return *this; }
    ByteBuffer& operator>>(int8_t& value) { value = read<int8_t>(); return *this; }
    ByteBuffer& operator>>(int16_t& value) { value = read<int16_t>(); return *this; }
    ByteBuffer& operator>>(int32_t& value) { value = read<int32_t>(); return *this; }
    ByteBuffer& operator>>(int64_t& value) { value = read<int64_t>(); return *this; }
    ByteBuffer& operator>>(float& value) { value = read<float>(); return *this; }
    ByteBuffer& operator>>(double& value) { value = read<double>(); return *this; }

    const uint8_t* contents() const { return _storage.empty() ? nullptr : &_storage[0]; }
    uint8_t* contents() { return _storage.empty() ? nullptr : &_storage[0]; }

    size_t rpos() const { return _rpos; }
    size_t wpos() const { return _wpos; }

    void rpos(size_t pos) { _rpos = pos; }
    void wpos(size_t pos) { _wpos = pos; }
};
