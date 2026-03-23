#pragma once

#include "N3Base.h"
#include "N3ParticleSystem.h"
#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <memory>
#include <vector>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

enum class WeatherType
{
    Clear,
    Cloudy,
    Rain,
    Snow,
    Storm,
    Fog
};

struct TimeOfDayParams
{
    float Time;
    float DayLength;
    XMFLOAT3 SunColor;
    XMFLOAT3 MoonColor;
    XMFLOAT3 AmbientDay;
    XMFLOAT3 AmbientNight;
    float SunIntensity;
    float MoonIntensity;
    float StarVisibility;
};

struct CloudParams
{
    float Coverage;
    float Density;
    float Speed;
    XMFLOAT2 WindDir;
    float Height;
    float Scale;
    XMFLOAT4 Color;
    bool VolumetricEnabled;
};

struct PrecipitationParams
{
    float Intensity;
    float Speed;
    float Size;
    float Spread;
    XMFLOAT3 Color;
    bool UseGPUParticles;
};

struct FogParams
{
    float Density;
    float HeightFalloff;
    float Start;
    float End;
    XMFLOAT3 Color;
    bool VolumetricEnabled;
};

struct WindParams
{
    XMFLOAT3 Direction;
    float Speed;
    float Gustiness;
    float Turbulence;
};

class CN3WeatherSystem : public CN3Base
{
public:
    CN3WeatherSystem();
    virtual ~CN3WeatherSystem();
    
    void Release();
    bool Create();
    void Update(float deltaTime);
    void Render();
    
    void SetWeather(WeatherType type, float transitionTime = 0.0f);
    void UpdateWeather(float deltaTime);
    WeatherType GetCurrentWeather() const { return m_CurrentWeather; }
    
    void SetTime(float hour);
    void SetDayLength(float seconds);
    float GetCurrentTime() const { return m_TimeParams.Time; }
    
    void SetTimeParams(const TimeOfDayParams& params);
    void SetCloudParams(const CloudParams& params);
    void SetPrecipitationParams(const PrecipitationParams& params);
    void SetFogParams(const FogParams& params);
    void SetWindParams(const WindParams& params);
    
    const TimeOfDayParams& GetTimeParams() const { return m_TimeParams; }
    const CloudParams& GetCloudParams() const { return m_CloudParams; }
    const PrecipitationParams& GetPrecipParams() const { return m_PrecipParams; }
    const FogParams& GetFogParams() const { return m_FogParams; }
    const WindParams& GetWindParams() const { return m_WindParams; }
    
protected:
    bool CreateBuffers();
    bool CreateTextures();
    void UpdateBuffers();
    
    void UpdateSky(float deltaTime);
    void UpdateClouds(float deltaTime);
    void UpdatePrecipitation(float deltaTime);
    void UpdateFog(float deltaTime);
    void UpdateWind(float deltaTime);
    
    void RenderSky();
    void RenderClouds();
    void RenderPrecipitation();
    void RenderFog();
    
    XMFLOAT3 CalculateSunPosition();
    XMFLOAT3 CalculateMoonPosition();
    float CalculateDayNightFactor();
    
protected:
    WeatherType m_CurrentWeather;
    WeatherType m_TargetWeather;
    float m_WeatherTransition;
    float m_WeatherTransitionTime;
    
    TimeOfDayParams m_TimeParams;
    CloudParams m_CloudParams;
    PrecipitationParams m_PrecipParams;
    FogParams m_FogParams;
    WindParams m_WindParams;
    
    struct
    {
        ComPtr<ID3D11Buffer> SkyboxVB;
        ComPtr<ID3D11Buffer> SkyboxIB;
        ComPtr<ID3D11ShaderResourceView> SkyboxDay;
        ComPtr<ID3D11ShaderResourceView> SkyboxNight;
        ComPtr<ID3D11ShaderResourceView> SunTexture;
        ComPtr<ID3D11ShaderResourceView> MoonTexture;
        ComPtr<ID3D11ShaderResourceView> StarField;
    } m_SkyResources;
    
    struct
    {
        ComPtr<ID3D11Texture3D> NoiseTexture;
        ComPtr<ID3D11ShaderResourceView> NoiseSRV;
        ComPtr<ID3D11Texture2D> WeatherMap;
        ComPtr<ID3D11ShaderResourceView> WeatherMapSRV;
        ComPtr<ID3D11Buffer> ConstantBuffer;
    } m_CloudResources;
    
    struct
    {
        std::unique_ptr<CN3ParticleSystem> RainSystem;
        std::unique_ptr<CN3ParticleSystem> SnowSystem;
        ComPtr<ID3D11Texture2D> RippleTexture;
        ComPtr<ID3D11ShaderResourceView> RippleSRV;
        ComPtr<ID3D11Buffer> ConstantBuffer;
    } m_PrecipResources;
    
    struct
    {
        ComPtr<ID3D11Texture3D> NoiseTexture;
        ComPtr<ID3D11ShaderResourceView> NoiseSRV;
        ComPtr<ID3D11Buffer> ConstantBuffer;
    } m_FogResources;
    
    struct WeatherBufferData
    {
        XMFLOAT4X4 SkyViewProj;
        XMFLOAT3 SunDirection;
        float Time;
        XMFLOAT3 SunColor;
        float SunIntensity;
        XMFLOAT3 MoonDirection;
        float StarVisibility;
        XMFLOAT3 MoonColor;
        float MoonIntensity;
        XMFLOAT3 CloudWindDir;
        float CloudCoverage;
        XMFLOAT4 CloudColor;
        XMFLOAT3 FogColor;
        float FogDensity;
        XMFLOAT3 WindDirection;
        float WindSpeed;
    };
    
    ComPtr<ID3D11Buffer> m_WeatherBuffer;
};
