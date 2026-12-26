// src: RTTI (.?AVCEffectData@@), schema CEffectData (sizeof 0x70), public Source SDK effect_dispatch_data.h
// server.dll:0x3dc680 (884 B) - CEffectData::operator=

#include <stddef.h>
#include <stdint.h>
#define GAME_DLL
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/mathlib/vector.h"
#include "source2/networkvar.h"

struct CUtlStringToken {
    uint32_t m_nHashCode;
    bool operator!=(const CUtlStringToken& rhs) const { return rhs.m_nHashCode != m_nHashCode; }
};

class CEffectData {
public:
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);
    virtual void OnNetworkStateChangedUnused1();
    virtual void OnNetworkStateChangedUnused2();

    typedef CEffectData ThisClass;
    CNetworkVar(Vector, m_vOrigin);                     // +0x08
    CNetworkVar(Vector, m_vStart);                      // +0x14
    CNetworkVar(Vector, m_vNormal);                     // +0x20
    CNetworkVar(Vector, m_vAngles);                     // +0x2c
    CNetworkVar(uint32_t, m_hEntity);                   // +0x38
    CNetworkVar(uint32_t, m_hOtherEntity);              // +0x3c
    CNetworkVar(float, m_flScale);                      // +0x40
    CNetworkVar(float, m_flMagnitude);                  // +0x44
    CNetworkVar(float, m_flRadius);                     // +0x48
    CNetworkVar(CUtlStringToken, m_nSurfaceProp);       // +0x4c
    CNetworkVar(int64_t, m_nEffectIndex);               // +0x50
    CNetworkVar(uint32_t, m_nDamageType);               // +0x58
    CNetworkVar(uint16_t, m_nMaterial);                 // +0x5c
    CNetworkVar(uint16_t, m_nHitBox);                   // +0x5e
    CNetworkVar(uint8_t, m_nColor);                     // +0x60
    CNetworkVar(uint8_t, m_fFlags);                     // +0x61
    CNetworkVar(uint8_t, m_nAttachmentIndex);           // +0x62
    CNetworkVar(CUtlStringToken, m_nAttachmentName);    // +0x64
    CNetworkVar(uint16_t, m_iEffectName);               // +0x68
    CNetworkVar(uint8_t, m_nExplosionType);             // +0x6a

    CEffectData& operator=(const CEffectData& src);
};
static_assert(sizeof(CEffectData) == 0x70, "CEffectData size");

CEffectData& CEffectData::operator=(const CEffectData& src) = default;
