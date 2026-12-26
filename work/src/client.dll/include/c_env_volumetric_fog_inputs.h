#pragma once
// src: schema client.dll C_EnvVolumetricFogController (reads client_entities.h read-only)
#include "../../../include/source2/client_entities.h"

// Client-side networked float: assignment only writes on change.
template <class T>
struct CNetworkVarT {
    T m_Value;
    CNetworkVarT& operator=(const T& v) { if (m_Value != v) { m_Value = v; } return *this; }
    CNetworkVarT& operator=(const CNetworkVarT& v) { return *this = v.m_Value; }
    operator const T&() const { return m_Value; }
};

struct CInputVariant {
    int64_t m_val;       // +0x00
    uint16_t m_nType;    // +0x08
    uint16_t m_nFlags;   // +0x0a
    float Float() const {
        // src: disasm 0x288990 (type 0x22 = float64)
        return (m_nType == 0x22) ? (float)*(const double*)&m_val : *(const float*)&m_val;
    }
};

struct CInputData {
    void* pActivator;    // +0x00
    void* pCaller;       // +0x08
    CInputVariant value; // +0x10
};
static_assert(offsetof(CInputData, value) == 0x10, "CInputData::value");

class C_EnvVolumetricFogController : public C_BaseEntity {
public:
    CNetworkVarT<float> m_flScattering;              // +0x4d8
    CNetworkVarT<float> m_flAnisotropy;              // +0x4dc
    float m_flFadeSpeed;               // +0x4e0
    CNetworkVarT<float> m_flDrawDistance;            // +0x4e4
    float m_flFadeInStart;             // +0x4e8
    float m_flFadeInEnd;               // +0x4ec
    float m_flIndirectStrength;        // +0x4f0
    int32_t m_nIndirectTextureDimX;    // +0x4f4
    int32_t m_nIndirectTextureDimY;    // +0x4f8
    int32_t m_nIndirectTextureDimZ;    // +0x4fc
    Vector m_vBoxMins;                 // +0x500
    Vector m_vBoxMaxs;                 // +0x50c
    bool m_bActive;                    // +0x518
    uint8_t m_nAlign519[3];
    CNetworkVarT<float> m_flStartAnisoTime;          // +0x51c
    CNetworkVarT<float> m_flStartScatterTime;        // +0x520
    CNetworkVarT<float> m_flStartDrawDistanceTime;   // +0x524
    CNetworkVarT<float> m_flStartAnisotropy;         // +0x528
    CNetworkVarT<float> m_flStartScattering;         // +0x52c
    CNetworkVarT<float> m_flStartDrawDistance;       // +0x530
    float m_flDefaultAnisotropy;       // +0x534
    float m_flDefaultScattering;       // +0x538
    float m_flDefaultDrawDistance;     // +0x53c
    bool m_bStartDisabled;             // +0x540
    bool m_bEnableIndirect;            // +0x541
    bool m_bIsMaster;                  // +0x542

    void InputSetScattering(CInputData& inputdata);   // src: str "InputSetScattering"
    void InputSetDrawDistance(CInputData& inputdata); // src: str "InputSetDrawDistance"
    void InputSetAnisotropy(CInputData& inputdata);   // src: str "InputSetAnisotropy"
};
static_assert(offsetof(C_EnvVolumetricFogController, m_flScattering) == 0x4d8, "off");
static_assert(offsetof(C_EnvVolumetricFogController, m_flStartScattering) == 0x52c, "off");
