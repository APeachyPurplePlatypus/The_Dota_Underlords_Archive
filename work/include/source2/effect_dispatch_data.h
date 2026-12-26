#pragma once
// src: schema CEffectData (server.dll class binding 0x115dd30, sizeof 0x70, 20 fields); constructor server.dll:0x3a3400
//      (stores the vtable 0xe1bbd0 and reports each field through slot 0 with (offset, -1,
//      ChangeAccessorFieldPathIndex_t())), copy assignment 0x3dc680; schema class ops 0x3dc5c0.
//      Public SDK game/shared/effect_dispatch_data.h (member names are the schema's).
// Networked effect description sent with DispatchEffect.

#include <stddef.h>
#include <stdint.h>

#ifdef CLIENT_DLL
#include "client_entities.h" // the same types
#else
#include "server_entities.h" // Vector, QAngle, CHandle, ChangeAccessorFieldPathIndex_t, GAME_DLL
#include "server_networkvector.h"

struct CEffectStringToken {
    CEffectStringToken() : m_nHashCode(0) {}
    CEffectStringToken(uint32_t h) : m_nHashCode(h) {}
    bool operator!=(const CEffectStringToken& other) const { return m_nHashCode != other.m_nHashCode; }
    uint32_t m_nHashCode;
};

template <class T, class Changer>
class CNetworkTokenBase {
public:
    CNetworkTokenBase() : m_Value(0) {}
    T& GetForModify() {
        Changer::NetworkStateChanged(this);
        return m_Value;
    }
    const T& operator=(const T& val) {
        if (m_Value != val) {
            Changer::NetworkStateChanged(this);
            m_Value = val;
        }
        return m_Value;
    }
    T m_Value;
};

#define CNetworkToken(name)                                                                                      \
    class NetworkVar_##name {                                                                                    \
    public:                                                                                                      \
        static void NetworkStateChanged(void* pVar) {                                                            \
            NetworkVarStateChanged<ThisClass>(pVar, offsetof(ThisClass, name), ChangeAccessorFieldPathIndex_t()); \
        }                                                                                                        \
    };                                                                                                           \
    CNetworkTokenBase<CEffectStringToken, NetworkVar_##name> name
#endif

class CEffectData {
public:
    typedef CEffectData ThisClass;
#ifdef CLIENT_DLL
    CEffectData(); // inline in the client, below
#else
    CEffectData();                               // server.dll:0x3a3400
#endif
    CEffectData& operator=(const CEffectData&);  // server.dll:0x3dc680
    // slot 0: called by the constructor for each field. guess: name (entity-side notification name)
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex);

#ifdef CLIENT_DLL
    Vector m_vOrigin;                    // +0x08
    Vector m_vStart;                     // +0x14
    Vector m_vNormal;                    // +0x20
    QAngle m_vAngles;                    // +0x2c
    CHandle<CBaseEntity> m_hEntity;      // +0x38
    CHandle<CBaseEntity> m_hOtherEntity; // +0x3c
    float m_flScale;                     // +0x40
    float m_flMagnitude;                 // +0x44
    float m_flRadius;                    // +0x48
    int32_t m_nSurfaceProp;              // +0x4c guess: 4-byte string token in the schema
    uint64_t m_nEffectIndex;             // +0x50 guess: 8-byte resource handle in the schema
    uint32_t m_nDamageType;              // +0x58
    uint16_t m_nMaterial;                // +0x5c
    uint16_t m_nHitBox;                  // +0x5e
    uint8_t m_nColor;                    // +0x60
    uint8_t m_fFlags;                    // +0x61
    int8_t m_nAttachmentIndex;           // +0x62 guess: one-byte attachment handle (next field is 4-aligned)
    int32_t m_nAttachmentName;           // +0x64 guess: 4-byte string token in the schema
    uint16_t m_iEffectName;              // +0x68
    uint8_t m_nExplosionType;            // +0x6a
#else
    CNetworkVector(m_vOrigin);                       // +0x08
    CNetworkVector(m_vStart);                        // +0x14
    CNetworkVector(m_vNormal);                       // +0x20
    CNetworkQAngle(m_vAngles);                       // +0x2c
    CNetworkHandle(CBaseEntity, m_hEntity);          // +0x38
    CNetworkHandle(CBaseEntity, m_hOtherEntity);     // +0x3c
    CNetworkVar(float, m_flScale);                   // +0x40
    CNetworkVar(float, m_flMagnitude);               // +0x44
    CNetworkVar(float, m_flRadius);                  // +0x48
    CNetworkToken(m_nSurfaceProp);                   // +0x4c
    CNetworkVar(uint64_t, m_nEffectIndex);           // +0x50
    CNetworkVar(uint32_t, m_nDamageType);            // +0x58
    CNetworkVar(uint16_t, m_nMaterial);              // +0x5c
    CNetworkVar(uint16_t, m_nHitBox);                // +0x5e
    CNetworkVar(uint8_t, m_nColor);                  // +0x60
    CNetworkVar(uint8_t, m_fFlags);                  // +0x61
    CNetworkVar(int8_t, m_nAttachmentIndex);         // +0x62
    CNetworkToken(m_nAttachmentName);                // +0x64
    CNetworkVar(uint16_t, m_iEffectName);            // +0x68
    CNetworkVar(uint8_t, m_nExplosionType);          // +0x6a
#endif
};
static_assert(offsetof(CEffectData, m_nAttachmentName) == 0x64, "CEffectData::m_nAttachmentName");
static_assert(offsetof(CEffectData, m_nExplosionType) == 0x6a, "CEffectData::m_nExplosionType");
static_assert(sizeof(CEffectData) == 0x70, "CEffectData size");

#ifdef CLIENT_DLL
// src: client.dll:0x868850, 0x8686c0 (the client constructor reports nothing). Public SDK CEffectData::CEffectData.
inline CEffectData::CEffectData()
    : m_flScale(1.0f), m_flMagnitude(0.0f), m_flRadius(0.0f), m_nSurfaceProp(0), m_nEffectIndex(0), m_nDamageType(0), m_nMaterial(0),
      m_nHitBox(0), m_nColor(0), m_fFlags(0), m_nAttachmentIndex(0), m_nAttachmentName(0), m_iEffectName(0), m_nExplosionType(0) {
    m_vOrigin.Zero();
    m_vStart.Zero();
    m_vNormal.Zero();
    m_vAngles.Init();
}
#endif
