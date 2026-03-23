#include "StdAfxBase.h"
#include "N3WeatherSystem.h"
#include "N3Texture.h"

CN3WeatherSystem::CN3WeatherSystem()
    : m_CurrentWeather(WeatherType::Clear)
    , m_TargetWeather(WeatherType::Clear)
    , m_WeatherTransition(0.0f)
    , m_WeatherTransitionTime(0.0f)
{
    m_TimeParams.Time = 12.0f;
    m_TimeParams.DayLength = 1800.0f;
    m_TimeParams.SunColor = XMFLOAT3(1.0f, 0.95f, 0.8f);
    m_TimeParams.MoonColor = XMFLOAT3(0.6f, 0.6f, 0.8f);
    m_TimeParams.AmbientDay = XMFLOAT3(0.2f, 0.2f, 0.2f);
    m_TimeParams.AmbientNight = XMFLOAT3(0.05f, 0.05f, 0.1f);
    m_TimeParams.SunIntensity = 1.0f;
    m_TimeParams.MoonIntensity = 0.3f;
    m_TimeParams.StarVisibility = 0.0f;
    
    m_CloudParams.Coverage = 0.0f;
    m_CloudParams.Density = 0.5f;
    m_CloudParams.Speed = 1.0f;
    m_CloudParams.WindDir = XMFLOAT2(1.0f, 0.0f);
    m_CloudParams.Height = 1000.0f;
    m_CloudParams.Scale = 2000.0f;
    m_CloudParams.Color = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
    m_CloudParams.VolumetricEnabled = true;
    
    m_PrecipParams.Intensity = 0.0f;
    m_PrecipParams.Speed = 1.0f;
    m_PrecipParams.Size = 1.0f;
    m_PrecipParams.Spread = 30.0f;
    m_PrecipParams.Color = XMFLOAT3(1.0f, 1.0f, 1.0f);
    m_PrecipParams.UseGPUParticles = true;
    
    m_FogParams.Density = 0.0f;
    m_FogParams.HeightFalloff = 0.1f;
    m_FogParams.Start = 100.0f;
    m_FogParams.End = 1000.0f;
    m_FogParams.Color = XMFLOAT3(0.8f, 0.8f, 0.8f);
    m_FogParams.VolumetricEnabled = true;
    
    m_WindParams.Direction = XMFLOAT3(1.0f, 0.0f, 0.0f);
    m_WindParams.Speed = 0.0f;
    m_WindParams.Gustiness = 0.2f;
    m_WindParams.Turbulence = 0.1f;
}

CN3WeatherSystem::~CN3WeatherSystem()
{
    Release();
}

void CN3WeatherSystem::Release()
{
    m_SkyResources = {};
    m_CloudResources = {};
    m_PrecipResources = {};
    m_FogResources = {};
    m_WeatherBuffer = nullptr;
    
    CN3Base::Release();
}

bool CN3WeatherSystem::Create()
{
    if (!CreateBuffers())
        return false;
        
    if (!CreateTextures())
        return false;
        
    m_PrecipResources.RainSystem = std::make_unique<CN3ParticleSystem>();
    m_PrecipResources.SnowSystem = std::make_unique<CN3ParticleSystem>();
    
    EmitterParams rainEmitter;
    rainEmitter.Direction = XMFLOAT3(0.0f, -1.0f, 0.0f);
    rainEmitter.SpawnRate = 1000.0f;
    rainEmitter.ParticleLifeMin = 1.0f;
    rainEmitter.ParticleLifeMax = 2.0f;
    rainEmitter.SpeedMin = 500.0f;
    rainEmitter.SpeedMax = 700.0f;
    rainEmitter.SizeMin = 0.1f;
    rainEmitter.SizeMax = 0.2f;
    rainEmitter.SpreadAngle = 0.1f;
    rainEmitter.ColorStart = XMFLOAT4(0.7f, 0.7f, 0.7f, 0.5f);
    rainEmitter.ColorEnd = XMFLOAT4(0.7f, 0.7f, 0.7f, 0.0f);
    rainEmitter.WorldSpace = true;
    
    PhysicsParams rainPhysics;
    rainPhysics.Gravity = XMFLOAT3(0.0f, -981.0f, 0.0f);
    rainPhysics.Wind = XMFLOAT3(0.0f, 0.0f, 0.0f);
    rainPhysics.Drag = 0.1f;
    rainPhysics.CollideWithTerrain = true;
    rainPhysics.AffectedByWind = true;
    
    RenderParams rainRender;
    rainRender.TexturePath = "Data\\Texture\\Effects\\Rain.dds";
    rainRender.AdditiveBlending = false;
    rainRender.SoftParticles = true;
    rainRender.StretchByVelocity = true;
    rainRender.StretchScale = 0.5f;
    
    if (!m_PrecipResources.RainSystem->Create(rainEmitter, rainPhysics, rainRender))
        return false;
        
    EmitterParams snowEmitter;
    snowEmitter.Direction = XMFLOAT3(0.0f, -1.0f, 0.0f);
    snowEmitter.SpawnRate = 500.0f;
    snowEmitter.ParticleLifeMin = 5.0f;
    snowEmitter.ParticleLifeMax = 8.0f;
    snowEmitter.SpeedMin = 50.0f;
    snowEmitter.SpeedMax = 100.0f;
    snowEmitter.SizeMin = 0.2f;
    snowEmitter.SizeMax = 0.4f;
    snowEmitter.SpreadAngle = 0.5f;
    snowEmitter.ColorStart = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
    snowEmitter.ColorEnd = XMFLOAT4(1.0f, 1.0f, 1.0f, 0.0f);
    snowEmitter.WorldSpace = true;
    
    PhysicsParams snowPhysics;
    snowPhysics.Gravity = XMFLOAT3(0.0f, -50.0f, 0.0f);
    snowPhysics.Wind = XMFLOAT3(0.0f, 0.0f, 0.0f);
    snowPhysics.Drag = 0.5f;
    snowPhysics.RotationSpeed = 1.0f;
    snowPhysics.CollideWithTerrain = true;
    snowPhysics.AffectedByWind = true;
    
    RenderParams snowRender;
    snowRender.TexturePath = "Data\\Texture\\Effects\\Snow.dds";
    snowRender.AdditiveBlending = false;
    snowRender.SoftParticles = true;
    
    if (!m_PrecipResources.SnowSystem->Create(snowEmitter, snowPhysics, snowRender))
        return false;
        
    return true;
}

void CN3WeatherSystem::Update(float deltaTime)
{
    m_TimeParams.Time += (deltaTime / m_TimeParams.DayLength) * 24.0f;
    if (m_TimeParams.Time >= 24.0f)
        m_TimeParams.Time -= 24.0f;
        
    UpdateWeather(deltaTime);
    
    UpdateSky(deltaTime);
    UpdateClouds(deltaTime);
    UpdatePrecipitation(deltaTime);
    UpdateFog(deltaTime);
    UpdateWind(deltaTime);
    
    UpdateBuffers();
}

void CN3WeatherSystem::Render()
{
    RenderSky();
    RenderClouds();
    RenderPrecipitation();
    RenderFog();
}

void CN3WeatherSystem::SetWeather(WeatherType type, float transitionTime)
{
    if (type == m_CurrentWeather)
        return;
        
    m_TargetWeather = type;
    m_WeatherTransition = 0.0f;
    m_WeatherTransitionTime = transitionTime;
    
    switch (type)
    {
        case WeatherType::Clear:
            m_CloudParams.Coverage = 0.1f;
            m_PrecipParams.Intensity = 0.0f;
            m_FogParams.Density = 0.0f;
            m_WindParams.Speed = 2.0f;
            break;
            
        case WeatherType::Cloudy:
            m_CloudParams.Coverage = 0.7f;
            m_PrecipParams.Intensity = 0.0f;
            m_FogParams.Density = 0.2f;
            m_WindParams.Speed = 5.0f;
            break;
            
        case WeatherType::Rain:
            m_CloudParams.Coverage = 0.9f;
            m_PrecipParams.Intensity = 0.7f;
            m_FogParams.Density = 0.4f;
            m_WindParams.Speed = 8.0f;
            break;
            
        case WeatherType::Snow:
            m_CloudParams.Coverage = 0.8f;
            m_PrecipParams.Intensity = 0.6f;
            m_FogParams.Density = 0.3f;
            m_WindParams.Speed = 3.0f;
            break;
            
        case WeatherType::Storm:
            m_CloudParams.Coverage = 1.0f;
            m_PrecipParams.Intensity = 1.0f;
            m_FogParams.Density = 0.6f;
            m_WindParams.Speed = 15.0f;
            break;
            
        case WeatherType::Fog:
            m_CloudParams.Coverage = 0.5f;
            m_PrecipParams.Intensity = 0.0f;
            m_FogParams.Density = 0.8f;
            m_WindParams.Speed = 1.0f;
            break;
    }
}

void CN3WeatherSystem::UpdateWeather(float deltaTime)
{
    if (m_WeatherTransitionTime <= 0.0f)
        return;
        
    m_WeatherTransition += deltaTime / m_WeatherTransitionTime;
    if (m_WeatherTransition >= 1.0f)
    {
        m_WeatherTransition = 1.0f;
        m_CurrentWeather = m_TargetWeather;
    }
}

void CN3WeatherSystem::SetTime(float hour)
{
    m_TimeParams.Time = hour;
    if (m_TimeParams.Time >= 24.0f)
        m_TimeParams.Time -= 24.0f;
}

void CN3WeatherSystem::SetDayLength(float seconds)
{
    m_TimeParams.DayLength = seconds;
}

void CN3WeatherSystem::SetTimeParams(const TimeOfDayParams& params)
{
    m_TimeParams = params;
}

void CN3WeatherSystem::SetCloudParams(const CloudParams& params)
{
    m_CloudParams = params;
}

void CN3WeatherSystem::SetPrecipitationParams(const PrecipitationParams& params)
{
    m_PrecipParams = params;
}

void CN3WeatherSystem::SetFogParams(const FogParams& params)
{
    m_FogParams = params;
}

void CN3WeatherSystem::SetWindParams(const WindParams& params)
{
    m_WindParams = params;
}

bool CN3WeatherSystem::CreateBuffers()
{
    D3D11_BUFFER_DESC desc = {};
    desc.ByteWidth = sizeof(WeatherBufferData);
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    
    HRESULT hr = CN3Base::s_pd3dDevice->CreateBuffer(&desc, nullptr,
                 m_WeatherBuffer.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    return true;
}

bool CN3WeatherSystem::CreateTextures()
{
    return true;
}

void CN3WeatherSystem::UpdateBuffers()
{
    if (!m_WeatherBuffer)
        return;
        
    D3D11_MAPPED_SUBRESOURCE mapped;
    HRESULT hr = CN3Base::s_pd3dDeviceContext->Map(m_WeatherBuffer.Get(), 0,
                D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    if (SUCCEEDED(hr))
    {
        WeatherBufferData* data = (WeatherBufferData*)mapped.pData;
        
        XMFLOAT3 sunDir = CalculateSunPosition();
        XMFLOAT3 moonDir = CalculateMoonPosition();
        
        float dayNight = CalculateDayNightFactor();
        
        XMStoreFloat4x4(&data->SkyViewProj, XMMatrixIdentity());
        data->SunDirection = sunDir;
        data->Time = m_TimeParams.Time;
        data->SunColor = m_TimeParams.SunColor;
        data->SunIntensity = m_TimeParams.SunIntensity * dayNight;
        data->MoonDirection = moonDir;
        data->StarVisibility = m_TimeParams.StarVisibility * (1.0f - dayNight);
        data->MoonColor = m_TimeParams.MoonColor;
        data->MoonIntensity = m_TimeParams.MoonIntensity * (1.0f - dayNight);
        data->CloudWindDir = m_CloudParams.WindDir;
        data->CloudCoverage = m_CloudParams.Coverage;
        data->CloudColor = m_CloudParams.Color;
        data->FogColor = m_FogParams.Color;
        data->FogDensity = m_FogParams.Density;
        data->WindDirection = m_WindParams.Direction;
        data->WindSpeed = m_WindParams.Speed;
        
        CN3Base::s_pd3dDeviceContext->Unmap(m_WeatherBuffer.Get(), 0);
    }
}

void CN3WeatherSystem::UpdateSky(float deltaTime)
{
}

void CN3WeatherSystem::UpdateClouds(float deltaTime)
{
}

void CN3WeatherSystem::UpdatePrecipitation(float deltaTime)
{
    if (m_PrecipResources.RainSystem)
    {
        bool shouldRain = (m_CurrentWeather == WeatherType::Rain ||
                          m_CurrentWeather == WeatherType::Storm);
                          
        if (shouldRain && !m_PrecipResources.RainSystem->IsPlaying())
        {
            m_PrecipResources.RainSystem->Play();
        }
        else if (!shouldRain && m_PrecipResources.RainSystem->IsPlaying())
        {
            m_PrecipResources.RainSystem->Stop();
        }
        
        m_PrecipResources.RainSystem->Update(deltaTime);
    }
    
    if (m_PrecipResources.SnowSystem)
    {
        bool shouldSnow = (m_CurrentWeather == WeatherType::Snow);
        
        if (shouldSnow && !m_PrecipResources.SnowSystem->IsPlaying())
        {
            m_PrecipResources.SnowSystem->Play();
        }
        else if (!shouldSnow && m_PrecipResources.SnowSystem->IsPlaying())
        {
            m_PrecipResources.SnowSystem->Stop();
        }
        
        m_PrecipResources.SnowSystem->Update(deltaTime);
    }
}

void CN3WeatherSystem::UpdateFog(float deltaTime)
{
}

void CN3WeatherSystem::UpdateWind(float deltaTime)
{
    static float time = 0.0f;
    time += deltaTime;
    
    float gustFactor = m_WindParams.Gustiness * sinf(time * 0.5f);
    float turbulenceFactor = m_WindParams.Turbulence * (
                                sinf(time * 2.0f) * 0.5f +
                                sinf(time * 3.7f) * 0.3f +
                                sinf(time * 5.3f) * 0.2f
                            );
                            
    if (m_PrecipResources.RainSystem)
    {
        PhysicsParams physics = m_PrecipResources.RainSystem->GetPhysicsParams();
        physics.Wind.x = m_WindParams.Direction.x * (m_WindParams.Speed + gustFactor + turbulenceFactor);
        physics.Wind.y = m_WindParams.Direction.y * (m_WindParams.Speed + gustFactor + turbulenceFactor);
        physics.Wind.z = m_WindParams.Direction.z * (m_WindParams.Speed + gustFactor + turbulenceFactor);
        m_PrecipResources.RainSystem->SetPhysicsParams(physics);
    }
    
    if (m_PrecipResources.SnowSystem)
    {
        PhysicsParams physics = m_PrecipResources.SnowSystem->GetPhysicsParams();
        physics.Wind.x = m_WindParams.Direction.x * (m_WindParams.Speed + gustFactor + turbulenceFactor) * 0.5f;
        physics.Wind.y = m_WindParams.Direction.y * (m_WindParams.Speed + gustFactor + turbulenceFactor) * 0.5f;
        physics.Wind.z = m_WindParams.Direction.z * (m_WindParams.Speed + gustFactor + turbulenceFactor) * 0.5f;
        m_PrecipResources.SnowSystem->SetPhysicsParams(physics);
    }
}

void CN3WeatherSystem::RenderSky()
{
}

void CN3WeatherSystem::RenderClouds()
{
}

void CN3WeatherSystem::RenderPrecipitation()
{
    if (m_PrecipResources.RainSystem)
    {
        m_PrecipResources.RainSystem->Render();
    }
    
    if (m_PrecipResources.SnowSystem)
    {
        m_PrecipResources.SnowSystem->Render();
    }
}

void CN3WeatherSystem::RenderFog()
{
}

XMFLOAT3 CN3WeatherSystem::CalculateSunPosition()
{
    float time = m_TimeParams.Time;
    float angle = ((time - 6.0f) / 24.0f) * XM_2PI;
    
    return XMFLOAT3(
               cosf(angle),
               sinf(angle),
               0.0f
           );
}

XMFLOAT3 CN3WeatherSystem::CalculateMoonPosition()
{
    float time = m_TimeParams.Time;
    float angle = ((time - 18.0f) / 24.0f) * XM_2PI;
    
    return XMFLOAT3(
               cosf(angle),
               sinf(angle),
               0.0f
           );
}

float CN3WeatherSystem::CalculateDayNightFactor()
{
    float time = m_TimeParams.Time;
    
    if (time > 6.0f && time < 18.0f)
    {
        float t = (time - 6.0f) / 12.0f;
        return sinf(t * XM_PI);
    }
    
    return 0.0f;
}
