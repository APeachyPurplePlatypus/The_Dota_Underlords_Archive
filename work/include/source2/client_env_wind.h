#pragma once
// src: RTTI (.?AVC_EnvWind@@, .?AVC_BaseEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_EnvWind, sizeof 1816, 1 field)
// Canonical Source 2 C_EnvWind header (reads client_entities.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "client_think_list.h"

// public SDK game/shared/envwind_shared.h CEnvWindShared, whose member order the offsets follow; the client data description
// (client.dll:0x846d70) names the class C_CEnvWindShared and gives +0x10..+0x2a.
struct CEnvWindSharedData {
    virtual ~CEnvWindSharedData(); // slot 0: client.dll:0x847420
    float m_flStartTime;         // +0x08 (+0x4e0 on C_EnvWind)
    int32_t m_iWindSeed;         // +0x0c (+0x4e4 on C_EnvWind)
    uint16_t m_iMinWind;         // +0x10
    uint16_t m_iMaxWind;         // +0x12
    int32_t m_windRadius;        // +0x14
    uint16_t m_iMinGust;         // +0x18
    uint16_t m_iMaxGust;         // +0x1a
    float m_flMinGustDelay;      // +0x1c
    float m_flMaxGustDelay;      // +0x20
    float m_flGustDuration;      // +0x24
    uint16_t m_iGustDirChange;   // +0x28
    Vector m_location;           // +0x2c
    int32_t m_iszGustSound;      // +0x38
    int32_t m_iWindDir;          // +0x3c
    float m_flWindSpeed;         // +0x40
    Vector m_currentWindVector;  // +0x44
    Vector m_CurrentSwayVector;  // +0x50
    Vector m_PrevSwayVector;     // +0x5c
    uint16_t m_iInitialWindDir;  // +0x68 (+0x540 on C_EnvWind)
    float m_flInitialWindSpeed;  // +0x6c (+0x544 on C_EnvWind)
    uint8_t m_Opaque70[0x1d0];   // +0x70..+0x240 // RULE-EXCEPTION: filler-member, opaque CEnvWindShared tail

    void Init(int32_t nEntIndex, int32_t nSeed, float flStartTime, int32_t nInitDir, float flInitSpeed); // src: client.dll:0x8476b0
    float WindThink(float flTime); // src: client.dll:0x8477b0; returns the time of the next think
};
static_assert(offsetof(CEnvWindSharedData, m_flStartTime) == 0x08, "CEnvWindSharedData::m_flStartTime");
static_assert(offsetof(CEnvWindSharedData, m_location) == 0x2c, "CEnvWindSharedData::m_location");
static_assert(offsetof(CEnvWindSharedData, m_currentWindVector) == 0x44, "CEnvWindSharedData::m_currentWindVector");
static_assert(offsetof(CEnvWindSharedData, m_iInitialWindDir) == 0x68, "CEnvWindSharedData::m_iInitialWindDir");
static_assert(offsetof(CEnvWindSharedData, m_flInitialWindSpeed) == 0x6c, "CEnvWindSharedData::m_flInitialWindSpeed");
static_assert(sizeof(CEnvWindSharedData) == 0x240, "CEnvWindSharedData size");

extern void EnvWind_BaseOnDataChanged(C_BaseEntity* pEnt, int32_t nUpdateType); // src: client.dll:0x7ca2b0
extern void EnvWind_BaseEntityUpdateOnRemove(C_BaseEntity* pEnt);               // src: client.dll:0x7c56c0
extern void EnvWind_ClientThinkThunk();                                         // src: client.dll:0x08fbfc

class C_EnvWind : public C_BaseEntity {
public:
    CEnvWindSharedData m_EnvWindShared; // +0x04d8..+0x0718 (1240)

    void OnDataChanged(int32_t nUpdateType); // src: client.dll:0x8c0ae0
    void UpdateOnRemove();                   // src: client.dll:0x8c0d60
    void ClientThink() override;             // slot 126: client.dll:0x8c0b80
};
static_assert(offsetof(C_EnvWind, m_EnvWindShared) == 0x4d8, "C_EnvWind::m_EnvWindShared");
static_assert(sizeof(C_EnvWind) == 1816, "C_EnvWind size");

// src: RTTI .?AVC_EnvWindClientside@@ (vtable client.dll:0xd9dd80; its base is C_BaseEntity), schema C_EnvWindClientside
class C_EnvWindClientside : public C_BaseEntity {
public:
    CEnvWindSharedData m_EnvWindShared; // +0x04d8..+0x0718

    void SpawnFromKeyValues(CEntityKeyValues* pKV) override; // slot 7: client.dll:0x8c0e00
    static void WindThink(C_EnvWindClientside* pWind);       // src: client.dll:0x8c0fe0 (public SDK name of the think function)
};
static_assert(offsetof(C_EnvWindClientside, m_EnvWindShared) == 0x4d8, "C_EnvWindClientside::m_EnvWindShared");
static_assert(sizeof(C_EnvWindClientside) == 1816, "C_EnvWindClientside size");
