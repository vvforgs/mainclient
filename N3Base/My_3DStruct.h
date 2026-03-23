#ifndef __MY_3DSTRUCT_H_
#define __MY_3DSTRUCT_H_

#include <d3d11.h>
#include <DirectXMath.h>
#include <string>

#include "../shared/types.h"

using namespace DirectX;

struct __Matrix44;

const float __PI = 3.141592654f;
const float __PI2 = 6.283185308f;
const float FRAME_SELFPLAY = FLT_MIN;

struct __Vector2 {
public:
    XMFLOAT2 v;

    void Zero() { v.x = v.y = 0.0f; }
    void Set(float fx, float fy) { v.x = fx; v.y = fy; }

    __Vector2() : v(0, 0) {}
    __Vector2(float fx, float fy) : v(fx, fy) {}
    __Vector2(const XMFLOAT2& vec) : v(vec) {}

    operator XMFLOAT2&() { return v; }
    operator const XMFLOAT2&() const { return v; }
};

struct __Vector3 {
public:
    union {
        struct { float x, y, z; };
        XMFLOAT3 v;
    };

    void Normalize() {
        XMVECTOR vec = XMLoadFloat3(&v);
        vec = XMVector3Normalize(vec);
        XMStoreFloat3(&v, vec);
    }

    float Magnitude() const {
        XMVECTOR vec = XMLoadFloat3(&v);
        XMVECTOR length = XMVector3Length(vec);
        float result;
        XMStoreFloat(&result, length);
        return result;
    }

    float Dot(const XMFLOAT3& vec) const {
        XMVECTOR v1 = XMLoadFloat3(&v);
        XMVECTOR v2 = XMLoadFloat3(&vec);
        XMVECTOR dot = XMVector3Dot(v1, v2);
        float result;
        XMStoreFloat(&result, dot);
        return result;
    }

    void Cross(const XMFLOAT3& v1, const XMFLOAT3& v2) {
        XMVECTOR vec1 = XMLoadFloat3(&v1);
        XMVECTOR vec2 = XMLoadFloat3(&v2);
        XMVECTOR cross = XMVector3Cross(vec1, vec2);
        XMStoreFloat3(&v, cross);
    }

    void Absolute() {
        x = fabsf(x);
        y = fabsf(y);
        z = fabsf(z);
    }

    void Zero() { x = y = z = 0.0f; }
    void Set(float fx, float fy, float fz) { x = fx; y = fy; z = fz; }

    __Vector3() : x(0), y(0), z(0) {}
    __Vector3(float fx, float fy, float fz) : x(fx), y(fy), z(fz) {}
    __Vector3(const XMFLOAT3& vec) : v(vec) {}

    operator XMFLOAT3&() { return v; }
    operator const XMFLOAT3&() const { return v; }

    const __Vector3& operator = (const __Vector3& vec) {
        v = vec.v;
        return *this;
    }

    __Vector3 operator + (const XMFLOAT3& vec) const {
        return __Vector3(v.x + vec.x, v.y + vec.y, v.z + vec.z);
    }

    __Vector3 operator - (const XMFLOAT3& vec) const {
        return __Vector3(v.x - vec.x, v.y - vec.y, v.z - vec.z);
    }

    __Vector3 operator * (const XMFLOAT3& vec) const {
        return __Vector3(v.x * vec.x, v.y * vec.y, v.z * vec.z);
    }

    __Vector3 operator / (const XMFLOAT3& vec) const {
        return __Vector3(v.x / vec.x, v.y / vec.y, v.z / vec.z);
    }

    __Vector3 operator * (float f) const {
        return __Vector3(v.x * f, v.y * f, v.z * f);
    }

    void operator += (const XMFLOAT3& vec) {
        v.x += vec.x;
        v.y += vec.y;
        v.z += vec.z;
    }

    void operator -= (const XMFLOAT3& vec) {
        v.x -= vec.x;
        v.y -= vec.y;
        v.z -= vec.z;
    }

    void operator *= (float fDelta) {
        v.x *= fDelta;
        v.y *= fDelta;
        v.z *= fDelta;
    }

    void operator *= (const __Vector3& vec) {
        v.x *= vec.x;
        v.y *= vec.y;
        v.z *= vec.z;
    }

    void operator *= (const __Matrix44& mtx);

    void operator /= (const XMFLOAT3& vec) {
        v.x /= vec.x;
        v.y /= vec.y;
        v.z /= vec.z;
    }

    __Vector3 operator + (float fDelta) const {
        return __Vector3(v.x + fDelta, v.y + fDelta, v.z + fDelta);
    }

    __Vector3 operator - (float fDelta) const {
        return __Vector3(v.x - fDelta, v.y - fDelta, v.z - fDelta);
    }

    __Vector3 operator / (float fDelta) const {
        return __Vector3(v.x / fDelta, v.y / fDelta, v.z / fDelta);
    }
};

struct __Quaternion {
public:
    union {
        struct { float x, y, z, w; };
        XMFLOAT4 q;
    };

    void Identity() {
        q = XMFLOAT4(0, 0, 0, 1);
    }

    void RotationAxis(const XMFLOAT3& axis, float angle) {
        XMVECTOR a = XMLoadFloat3(&axis);
        XMVECTOR quat = XMQuaternionRotationAxis(a, angle);
        XMStoreFloat4(&q, quat);
    }

    void RotationMatrix(const XMFLOAT4X4& mtx) {
        XMMATRIX m = XMLoadFloat4x4(&mtx);
        XMVECTOR quat = XMQuaternionRotationMatrix(m);
        XMStoreFloat4(&q, quat);
    }

    void Slerp(const __Quaternion& q1, const __Quaternion& q2, float t) {
        XMVECTOR v1 = XMLoadFloat4(&q1.q);
        XMVECTOR v2 = XMLoadFloat4(&q2.q);
        XMVECTOR result = XMQuaternionSlerp(v1, v2, t);
        XMStoreFloat4(&q, result);
    }

    void Multiply(const __Quaternion& q1, const __Quaternion& q2) {
        XMVECTOR v1 = XMLoadFloat4(&q1.q);
        XMVECTOR v2 = XMLoadFloat4(&q2.q);
        XMVECTOR result = XMQuaternionMultiply(v1, v2);
        XMStoreFloat4(&q, result);
    }

    void Conjugate() {
        XMVECTOR v = XMLoadFloat4(&q);
        XMStoreFloat4(&q, XMQuaternionConjugate(v));
    }

    void Normalize() {
        XMVECTOR v = XMLoadFloat4(&q);
        XMStoreFloat4(&q, XMQuaternionNormalize(v));
    }

    __Quaternion() { Identity(); }
    __Quaternion(float fx, float fy, float fz, float fw) : x(fx), y(fy), z(fz), w(fw) {}
    __Quaternion(const XMFLOAT4& quat) : q(quat) {}

    operator XMFLOAT4&() { return q; }
    operator const XMFLOAT4&() const { return q; }

    __Quaternion& operator = (const XMFLOAT4& quat) { q = quat; return *this; }
};

struct __Matrix44 {
public:
    union {
        struct {
            float _11, _12, _13, _14;
            float _21, _22, _23, _24;
            float _31, _32, _33, _34;
            float _41, _42, _43, _44;
        };
        XMFLOAT4X4 m;
    };

    void Zero() { 
        m = XMFLOAT4X4(0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0);
    }

    void Identity() {
        m = XMFLOAT4X4(1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1);
    }

    __Vector3 Pos() const {
        return __Vector3(_41, _42, _43);
    }

    void PosSet(float x, float y, float z) {
        _41 = x; _42 = y; _43 = z;
    }

    void PosSet(const XMFLOAT3& v) {
        _41 = v.x; _42 = v.y; _43 = v.z;
    }

    void RotationX(float fRadian) {
        XMMATRIX rot = XMMatrixRotationX(fRadian);
        XMStoreFloat4x4(&m, rot);
    }

    void RotationY(float fRadian) {
        XMMATRIX rot = XMMatrixRotationY(fRadian);
        XMStoreFloat4x4(&m, rot);
    }

    void RotationZ(float fRadian) {
        XMMATRIX rot = XMMatrixRotationZ(fRadian);
        XMStoreFloat4x4(&m, rot);
    }

    void Rotation(float fX, float fY, float fZ) {
        XMMATRIX rot = XMMatrixRotationRollPitchYaw(fX, fY, fZ);
        XMStoreFloat4x4(&m, rot);
    }

    void Scale(float sx, float sy, float sz) {
        XMMATRIX scale = XMMatrixScaling(sx, sy, sz);
        XMStoreFloat4x4(&m, scale);
    }

    
    void Scale(const __Vector3& v) {
        XMMATRIX scale = XMMatrixScaling(v.x, v.y, v.z);
        XMStoreFloat4x4(&m, scale);
    }

    void Scale(float s) {
        XMMATRIX scale = XMMatrixScaling(s, s, s);
        XMStoreFloat4x4(&m, scale);
    }

    __Matrix44() { Identity(); }
    __Matrix44(const XMFLOAT4X4& mtx) : m(mtx) {}

    operator XMFLOAT4X4&() { return m; }
    operator const XMFLOAT4X4&() const { return m; }

    void operator *= (const XMFLOAT4X4& mtx) {
        XMMATRIX m1 = XMLoadFloat4x4(&m);
        XMMATRIX m2 = XMLoadFloat4x4(&mtx);
        XMStoreFloat4x4(&m, XMMatrixMultiply(m1, m2));
    }

    void operator += (const XMFLOAT3& v) {
        _41 += v.x;
        _42 += v.y;
        _43 += v.z;
    }

    void operator -= (const XMFLOAT3& v) {
        _41 -= v.x;
        _42 -= v.y;
        _43 -= v.z;
    }

    void operator = (const __Quaternion& q) {
        XMMATRIX rot = XMMatrixRotationQuaternion(XMLoadFloat4(&q.q));
        XMStoreFloat4x4(&m, rot);
    }
};

inline void __Vector3::operator *= (const __Matrix44& mtx) {
    XMMATRIX m = XMLoadFloat4x4(&mtx.m);
    XMVECTOR vec = XMLoadFloat3(&v);
    XMVECTOR result = XMVector3TransformCoord(vec, m);
    XMStoreFloat3(&v, result);
}

inline __Vector3 operator * (const __Vector3& v, const __Matrix44& mtx) {
    XMMATRIX m = XMLoadFloat4x4(&mtx.m);
    XMVECTOR vec = XMLoadFloat3(&v.v);
    XMVECTOR result = XMVector3TransformCoord(vec, m);
    __Vector3 out;
    XMStoreFloat3(&out.v, result);
    return out;
}

struct __ColorValue {
public:
    XMFLOAT4 v;
    
    float& r() { return v.x; }
    float& g() { return v.y; }
    float& b() { return v.z; }
    float& a() { return v.w; }
    float r() const { return v.x; }
    float g() const { return v.y; }
    float b() const { return v.z; }
    float a() const { return v.w; }
    
    D3DCOLOR ToD3DCOLOR() const {
        return D3DCOLOR_ARGB(
            (uint32_t)(v.w * 255.0f) & 0xFF,
            (uint32_t)(v.x * 255.0f) & 0xFF,
            (uint32_t)(v.y * 255.0f) & 0xFF,
            (uint32_t)(v.z * 255.0f) & 0xFF
        );
    }

    void operator = (const XMFLOAT4& cv) { v = cv; }
    void operator = (D3DCOLOR c) {
        v.w = ((c >> 24) & 0xFF) / 255.0f;
        v.x = ((c >> 16) & 0xFF) / 255.0f;
        v.y = ((c >> 8) & 0xFF) / 255.0f;
        v.z = (c & 0xFF) / 255.0f;
    }
    void Set(float r, float g, float b, float a) { v.x = r; v.y = g; v.z = b; v.w = a; }

    __ColorValue() : v(1.0f, 1.0f, 1.0f, 1.0f) {}
    __ColorValue(float r, float g, float b, float a) : v(r, g, b, a) {}

    operator XMFLOAT4&() { return v; }
    operator const XMFLOAT4&() const { return v; }

    void operator += (float fDelta) { v.x += fDelta; v.y += fDelta; v.z += fDelta; v.w += fDelta; }
    void operator -= (float fDelta) { v.x -= fDelta; v.y -= fDelta; v.z -= fDelta; v.w -= fDelta; }
    void operator *= (float fDelta) { v.x *= fDelta; v.y *= fDelta; v.z *= fDelta; v.w *= fDelta; }
    void operator /= (float fDelta) { v.x /= fDelta; v.y /= fDelta; v.z /= fDelta; v.w /= fDelta; }

    bool operator == (const __ColorValue& cv) const { return v.x == cv.v.x && v.y == cv.v.y && v.z == cv.v.z && v.w == cv.v.w; }
    bool operator != (const __ColorValue& cv) const { return !(*this == cv); }

    __ColorValue operator + (const __ColorValue& cv) const { return __ColorValue(v.x + cv.v.x, v.y + cv.v.y, v.z + cv.v.z, v.w + cv.v.w); }
    __ColorValue operator - (const __ColorValue& cv) const { return __ColorValue(v.x - cv.v.x, v.y - cv.v.y, v.z - cv.v.z, v.w - cv.v.w); }
    __ColorValue operator * (const __ColorValue& cv) const { return __ColorValue(v.x * cv.v.x, v.y * cv.v.y, v.z * cv.v.z, v.w * cv.v.w); }
    __ColorValue operator * (float fDelta) const { return __ColorValue(v.x * fDelta, v.y * fDelta, v.z * fDelta, v.w * fDelta); }
};

struct __Material {
    __ColorValue Diffuse;
    __ColorValue Ambient;
    __ColorValue Specular;
    __ColorValue Emissive;
    float Power;
    int nRenderFlags;
    uint32_t dwSrcBlend;
    uint32_t dwDestBlend;

    void Init() {
        Diffuse.Set(1, 1, 1, 1);
        Ambient.Set(0, 0, 0, 1);
        Specular.Set(0, 0, 0, 1);
        Emissive.Set(0, 0, 0, 1);
        Power = 0;
        nRenderFlags = 0;
        dwSrcBlend = 0;
        dwDestBlend = 0;
    }

    __Material() { Init(); }
};

struct VertexPositionNormalTexture {
    XMFLOAT3 Position;
    XMFLOAT3 Normal;
    XMFLOAT2 TexCoord;

    VertexPositionNormalTexture() : Position(0,0,0), Normal(0,0,0), TexCoord(0,0) {}
    VertexPositionNormalTexture(XMFLOAT3 pos, XMFLOAT3 norm, XMFLOAT2 tex) 
        : Position(pos), Normal(norm), TexCoord(tex) {}
};

struct VertexPositionColor {
    XMFLOAT3 Position;
    XMFLOAT4 Color;

    VertexPositionColor() : Position(0,0,0), Color(1,1,1,1) {}
    VertexPositionColor(XMFLOAT3 pos, XMFLOAT4 col) 
        : Position(pos), Color(col) {}
};

inline XMFLOAT4 RGBAToFloat4(uint32_t rgba) {
    return XMFLOAT4(
        ((rgba >> 16) & 0xFF) / 255.0f,
        ((rgba >> 8) & 0xFF) / 255.0f,
        (rgba & 0xFF) / 255.0f,
        ((rgba >> 24) & 0xFF) / 255.0f
    );
}

inline uint32_t Float4ToRGBA(const XMFLOAT4& color) {
    return (
        (uint32_t(color.w * 255.0f) << 24) |
        (uint32_t(color.x * 255.0f) << 16) |
        (uint32_t(color.y * 255.0f) << 8) |
        uint32_t(color.z * 255.0f)
    );
}

struct __VertexT1 {
    float x, y, z;
    float nx, ny, nz;
    float tu, tv;

    void Set(float fx, float fy, float fz, float fnx, float fny, float fnz, float fu, float fv) {
        x = fx; y = fy; z = fz;
        nx = fnx; ny = fny; nz = fnz;
        tu = fu; tv = fv;
    }

    __VertexT1() : x(0), y(0), z(0), nx(0), ny(0), nz(0), tu(0), tv(0) {}
};

struct __VertexT2 {
    float x, y, z;
    float nx, ny, nz;
    float tu1, tv1;
    float tu2, tv2;

    void Set(float fx, float fy, float fz, float fnx, float fny, float fnz, float fu1, float fv1, float fu2, float fv2) {
        x = fx; y = fy; z = fz;
        nx = fnx; ny = fny; nz = fnz;
        tu1 = fu1; tv1 = fv1;
        tu2 = fu2; tv2 = fv2;
    }

    __VertexT2() : x(0), y(0), z(0), nx(0), ny(0), nz(0), tu1(0), tv1(0), tu2(0), tv2(0) {}
};

struct __VertexColor {
    float x, y, z;
    uint32_t color;

    void Set(float fx, float fy, float fz, uint32_t clr) {
        x = fx; y = fy; z = fz;
        color = clr;
    }

    __VertexColor() : x(0), y(0), z(0), color(0xFFFFFFFF) {}
};

struct __VertexTransformed {
    float x, y, z;
    float rhw;
    uint32_t color;
    float tu, tv;

    void Set(float fx, float fy, float fz, float frhw, uint32_t clr, float fu, float fv) {
        x = fx; y = fy; z = fz;
        rhw = frhw;
        color = clr;
        tu = fu; tv = fv;
    }

    __VertexTransformed() : x(0), y(0), z(0), rhw(1.0f), color(0xFFFFFFFF), tu(0), tv(0) {}
};

struct __VertexXyzColorT1 {
    float x, y, z;
    uint32_t color;
    float tu, tv;

    __VertexXyzColorT1() : x(0), y(0), z(0), color(0xFFFFFFFF), tu(0), tv(0) {}
};

struct __VertexXyzColorT2 {
    float x, y, z;
    uint32_t color;
    float tu1, tv1;
    float tu2, tv2;

    __VertexXyzColorT2() : x(0), y(0), z(0), color(0xFFFFFFFF), tu1(0), tv1(0), tu2(0), tv2(0) {}
};

struct __VertexXyzT1 {
    float x, y, z;
    float tu, tv;

    __VertexXyzT1() : x(0), y(0), z(0), tu(0), tv(0) {}
};

struct __VertexXyzColor {
    float x, y, z;
    uint32_t color;

    __VertexXyzColor() : x(0), y(0), z(0), color(0xFFFFFFFF) {}
    void Set(const __Vector3& v, uint32_t cr) { x = v.x; y = v.y; z = v.z; color = cr; }
    void Set(float fx, float fy, float fz, uint32_t cr) { x = fx; y = fy; z = fz; color = cr; }
};

struct __VertexXyzNormal {
    float x, y, z;
    float nx, ny, nz;

    __VertexXyzNormal() : x(0), y(0), z(0), nx(0), ny(0), nz(0) {}
    void Set(float fx, float fy, float fz, float fnx, float fny, float fnz) {
        x = fx; y = fy; z = fz;
        nx = fnx; ny = fny; nz = fnz;
    }
};

inline bool _IntersectTriangle(const __Vector3& vOrig, const __Vector3& vDir,
                               const __Vector3& v0, const __Vector3& v1, const __Vector3& v2,
                               float& t, float& u, float& v, __Vector3* pVCol = nullptr)
{
    __Vector3 edge1 = v1 - v0;
    __Vector3 edge2 = v2 - v0;
    __Vector3 pvec;
    pvec.Cross(vDir, edge2);
    float det = edge1.Dot(pvec);
    if (fabs(det) < 0.0001f) return false;
    float invDet = 1.0f / det;
    __Vector3 tvec = vOrig - v0;
    u = tvec.Dot(pvec) * invDet;
    if (u < 0.0f || u > 1.0f) return false;
    __Vector3 qvec;
    qvec.Cross(tvec, edge1);
    v = vDir.Dot(qvec) * invDet;
    if (v < 0.0f || u + v > 1.0f) return false;
    t = edge2.Dot(qvec) * invDet;
    if (pVCol) *pVCol = vOrig + vDir * t;
    return t > 0.0f;
}

inline bool _IntersectTriangle(const __Vector3& vOrig, const __Vector3& vDir,
                               const __Vector3& v0, const __Vector3& v1, const __Vector3& v2)
{
    float t, u, v;
    return _IntersectTriangle(vOrig, vDir, v0, v1, v2, t, u, v, nullptr);
}

#endif
