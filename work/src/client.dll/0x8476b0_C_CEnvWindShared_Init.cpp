// src: schema (C_CEnvWindShared: m_flStartTime..m_iEntIndex),
//      RTTI (.?AVC_CEnvWindShared@@),
//      Source SDK env_wind_shared.cpp CEnvWindShared::Init (client.dll:0x8476b0, 245 B)

#include <stddef.h>
#include <stdint.h>

#include "source2/client_networkvar.h"
#include "source2/vstdlib_random.h"

class CUniformRandomStream : public IUniformRandomStream {
public:
    virtual void SetSeed(int iSeed) override;
    virtual float RandomFloat(float flMinVal = 0.0f, float flMaxVal = 1.0f) override;
    virtual int RandomInt(int iMinVal, int iMaxVal) override;
    virtual float RandomFloatExp(float flMinVal = 0.0f, float flMaxVal = 1.0f, float flExponent = 1.0f) override;

private:
    int32_t m_idum;         // +0x08
    int32_t m_iy;           // +0x0c
    int32_t m_iv[32];       // +0x10..+0x90
    uint32_t m_nMutexOwner; // +0x90
    int32_t m_nMutexDepth;  // +0x94
    uint64_t m_nAlign98;    // +0x98
};
static_assert(sizeof(CUniformRandomStream) == 0xa0, "CUniformRandomStream size");

class C_CEnvWindShared {
public:
    virtual ~C_CEnvWindShared();                  // +0x00
    CNetworkVarBase<float> m_flStartTime;         // +0x08
    CNetworkVarBase<int32_t> m_iWindSeed;         // +0x0c
    CNetworkVarBase<uint16_t> m_iMinWind;         // +0x10
    CNetworkVarBase<uint16_t> m_iMaxWind;         // +0x12
    int32_t m_windRadius;                         // +0x14
    CNetworkVarBase<uint16_t> m_iMinGust;         // +0x18
    CNetworkVarBase<uint16_t> m_iMaxGust;         // +0x1a
    CNetworkVarBase<float> m_flMinGustDelay;      // +0x1c
    CNetworkVarBase<float> m_flMaxGustDelay;      // +0x20
    CNetworkVarBase<float> m_flGustDuration;      // +0x24
    CNetworkVarBase<uint16_t> m_iGustDirChange;   // +0x28
    uint16_t m_nAlign2a;                          // +0x2a
    Vector m_location;                            // +0x2c
    int32_t m_iszGustSound;                       // +0x38
    int32_t m_iWindDir;                           // +0x3c
    float m_flWindSpeed;                          // +0x40
    Vector m_currentWindVector;                   // +0x44
    Vector m_CurrentSwayVector;                   // +0x50
    Vector m_PrevSwayVector;                      // +0x5c
    CNetworkVarBase<uint16_t> m_iInitialWindDir;  // +0x68
    uint16_t m_nAlign6a;                          // +0x6a
    CNetworkVarBase<float> m_flInitialWindSpeed;  // +0x6c
    float m_flVariationTime;                      // +0x70
    float m_flSwayTime;                           // +0x74
    float m_flSimTime;                            // +0x78
    float m_flSwitchTime;                         // +0x7c
    float m_flAveWindSpeed;                       // +0x80
    bool m_bGusting;                              // +0x84
    uint8_t m_nAlign85;                           // +0x85
    uint16_t m_nAlign86;                          // +0x86
    float m_flWindAngleVariation;                 // +0x88
    float m_flWindSpeedVariation;                 // +0x8c
    int32_t m_iEntIndex;                          // +0x90
    uint32_t m_nAlign94;                          // +0x94
    CUniformRandomStream m_Stream;                // +0x98
    CUniformRandomStream m_WindVariationStream;   // +0x138

    void Init(int32_t nEntIndex, int32_t iRandomSeed, float flTime, int32_t iInitialWindYaw, float flInitialWindSpeed);
};

static_assert(offsetof(C_CEnvWindShared, m_flStartTime) == 0x08, "m_flStartTime");
static_assert(offsetof(C_CEnvWindShared, m_iWindSeed) == 0x0c, "m_iWindSeed");
static_assert(offsetof(C_CEnvWindShared, m_iWindDir) == 0x3c, "m_iWindDir");
static_assert(offsetof(C_CEnvWindShared, m_flWindSpeed) == 0x40, "m_flWindSpeed");
static_assert(offsetof(C_CEnvWindShared, m_iInitialWindDir) == 0x68, "m_iInitialWindDir");
static_assert(offsetof(C_CEnvWindShared, m_flInitialWindSpeed) == 0x6c, "m_flInitialWindSpeed");
static_assert(offsetof(C_CEnvWindShared, m_flVariationTime) == 0x70, "m_flVariationTime");
static_assert(offsetof(C_CEnvWindShared, m_flSimTime) == 0x78, "m_flSimTime");
static_assert(offsetof(C_CEnvWindShared, m_flSwitchTime) == 0x7c, "m_flSwitchTime");
static_assert(offsetof(C_CEnvWindShared, m_flAveWindSpeed) == 0x80, "m_flAveWindSpeed");
static_assert(offsetof(C_CEnvWindShared, m_bGusting) == 0x84, "m_bGusting");
static_assert(offsetof(C_CEnvWindShared, m_flWindAngleVariation) == 0x88, "m_flWindAngleVariation");
static_assert(offsetof(C_CEnvWindShared, m_flWindSpeedVariation) == 0x8c, "m_flWindSpeedVariation");
static_assert(offsetof(C_CEnvWindShared, m_iEntIndex) == 0x90, "m_iEntIndex");
static_assert(offsetof(C_CEnvWindShared, m_Stream) == 0x98, "m_Stream");
static_assert(offsetof(C_CEnvWindShared, m_WindVariationStream) == 0x138, "m_WindVariationStream");

void C_CEnvWindShared::Init(int32_t nEntIndex, int32_t iRandomSeed, float flTime, int32_t iInitialWindYaw, float flInitialWindSpeed) {
    m_iEntIndex = nEntIndex;
    m_flWindAngleVariation = m_flWindSpeedVariation = 1.0f;
    m_flStartTime = m_flSimTime = m_flSwitchTime = m_flVariationTime = flTime;
    m_iWindSeed = iRandomSeed;
    m_Stream.SetSeed(iRandomSeed);
    m_WindVariationStream.SetSeed(iRandomSeed);
    m_iWindDir = (m_iInitialWindDir = static_cast<uint16_t>(iInitialWindYaw));
    uint16_t nShortAngle = static_cast<uint16_t>(static_cast<float>(m_iInitialWindDir) * (65536.0f / 360.0f));
    m_iInitialWindDir = static_cast<uint16_t>(static_cast<float>(nShortAngle) * (360.0f / 65536.0f));
    m_flAveWindSpeed = m_flWindSpeed = (m_flInitialWindSpeed = flInitialWindSpeed);
    m_bGusting = true;
}
