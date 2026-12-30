#pragma once
// src: RTTI (.?AVC_ParticleSystem@@, .?AVC_BaseModelEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_ParticleSystem, sizeof 2936, 14 fields)
// Canonical Source 2 C_ParticleSystem header (reads client_entities.h, client_dac_worldparticles.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "variant.h" // inputdata_t
#include "client_dac_worldparticles.h"

struct CParticleStrongHandle {
    CDacWpResourceBinding* m_pBinding; // +0x00

    // forceinline: Valve CStrongHandle::~CStrongHandle FORCEINLINE inlined twice into client.dll:0x73e180
    __forceinline ~CParticleStrongHandle() {
        if (m_pBinding) {
            if (g_pDacWpResourceSystem) {
                if ((m_pBinding->m_nFlags & 0x20u) != 0) {
                    g_pDacWpResourceSystem->TrackRelease(m_pBinding, 2, &m_pBinding);
                }
                // volatile: lock dec refcount at client.dll:0x73e1d2 / 0x73e287
                _InterlockedDecrement(static_cast<volatile long*>(static_cast<void*>(&m_pBinding->m_nRefCount)));
                if (g_pDacWpResourceSystem) {
                    // volatile: atomic refcount load at client.dll:0x73e1e2 / 0x73e297
                    int32_t nRef = *static_cast<const volatile int32_t*>(static_cast<const void*>(&m_pBinding->m_nRefCount));
                    if (nRef == 0) {
                        g_pDacWpResourceSystem->ReleaseResource(m_pBinding);
                    }
                }
                m_pBinding = nullptr;
            }
        }
    }
};
static_assert(sizeof(CParticleStrongHandle) == 0x08, "CParticleStrongHandle size");

class IParticleTimeManager {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual float GetCurrentTime(); // slot 23 (+0xb8)
};

extern IParticleTimeManager* g_pParticleTimeManager; // src: client.dll:0x118e828

extern bool Particle_UpdateDataChangeEvent(C_BaseEntity* pEnt, int32_t nUpdateType, uint64_t* pEventRef); // src: client.dll:0x81c820
extern void ParticleSystem_BasePostDataUpdate(C_BaseEntity* pEnt, DataUpdateType_t updateType); // src: client.dll:0x7c6d60
extern void ParticleSystem_ClientThinkThunk(); // src: client.dll:0x08fbfc (calls C_BaseEntity slot 126, ClientThink)

struct CEntityPrecacheContext; // work/src/server.dll/include/EntityPrecacheContext.h

class C_ParticleSystem : public C_BaseModelEntity {
public:
    char m_szSnapshotFileName[260];                 // +0x06e8 (1768)
    bool m_bActive;                                 // +0x07ec (2028)
    uint8_t m_nAlign7ED[3];                         // +0x07ed..+0x07f0
    int32_t m_nStopType;                            // +0x07f0 (2032)
    uint32_t m_nAlign7F4;                           // +0x07f4
    CParticleStrongHandle m_iEffectIndex;           // +0x07f8 (2040)
    float m_flStartTime;                            // +0x0800 (2048)
    Vector m_vServerControlPoints[4];               // +0x0804 (2052)
    uint8_t m_iServerControlPointAssignments[4];    // +0x0834 (2100)
    CBaseHandle m_hControlPointEnts[64];            // +0x0838 (2104)
    bool m_bNoSave;                                 // +0x0938 (2360)
    bool m_bStartActive;                            // +0x0939 (2361)
    uint8_t m_nAlign93A[6];                         // +0x093a..+0x0940
    CUtlSymbolLarge m_iszEffectName;                // +0x0940 (2368)
    CUtlSymbolLarge m_iszControlPointNames[64];     // +0x0948 (2376)
    CDacWpParticleLink m_pEffect;                   // +0x0b48 (2888)
    bool m_bOldActive;                              // +0x0b68 (2920)
    uint8_t m_nAlignB69[7];                         // +0x0b69..+0x0b70
    CParticleStrongHandle m_hSnapshot;              // +0x0b70 (2928, inside m_bOldActive schema span)

    C_ParticleSystem();
    void ClientThink() override; // vtable slot 126 (+0x3f0), src: client.dll:0x73f330
    virtual const CParticleStrongHandle& GetEffectIndex() const; // vtable slot 212 (+0x6a0), src: client.dll:0x73d3c0
    void PreDataUpdate(int32_t nUpdateType); // src: client.dll:0x73f0c0
    void PostDataUpdate(DataUpdateType_t updateType); // vtable slot 8 (+0x40), src: client.dll:0x73f140
    void Precache(CEntityPrecacheContext* pContext); // vtable slot 5 (+0x28), client.dll:0x73e2f0

    // src: str "InputStop" / "InputStopEndCap" / "InputDestroy" (class data description client.dll:0x73ffbb names the
    //      three bodies); Source SDK game/server/particle_system.cpp CParticleSystem::InputStop / InputDestroy /
    //      InputStopEndCap = StopParticleSystem( STOP_NORMAL / STOP_DESTROY_IMMEDIATELY / STOP_PLAY_ENDCAP ).
    void InputStop(inputdata_t& inputdata);       // client.dll:0x73eda0
    void InputDestroy(inputdata_t& inputdata);    // client.dll:0x73edf0
    void InputStopEndCap(inputdata_t& inputdata); // client.dll:0x73ee40
    void InputSetControlPoint(inputdata_t& inputdata);                      // client.dll:0x73ee90 (class data description)
    bool SetControlPointValue(int nControlPoint, const Vector& vecValue); // src: client.dll:0x73ef40 (Source 2 server class name)
    void StartParticleSystem();                   // client.dll:0x73eab0 guess: name (does nothing while m_bActive is set)
    void UpdateParticleEffectState();             // client.dll:0x73ecb0 guess: name (starts or stops the client effect from m_bActive / m_nStopType; every input ends in it)
};
static_assert(offsetof(C_ParticleSystem, m_szSnapshotFileName) == 0x6e8, "C_ParticleSystem::m_szSnapshotFileName");
static_assert(offsetof(C_ParticleSystem, m_bActive) == 0x7ec, "C_ParticleSystem::m_bActive");
static_assert(offsetof(C_ParticleSystem, m_iEffectIndex) == 0x7f8, "C_ParticleSystem::m_iEffectIndex");
static_assert(offsetof(C_ParticleSystem, m_hControlPointEnts) == 0x838, "C_ParticleSystem::m_hControlPointEnts");
static_assert(offsetof(C_ParticleSystem, m_iszEffectName) == 0x940, "C_ParticleSystem::m_iszEffectName");
static_assert(offsetof(C_ParticleSystem, m_pEffect) == 0xb48, "C_ParticleSystem::m_pEffect");
static_assert(offsetof(C_ParticleSystem, m_bOldActive) == 0xb68, "C_ParticleSystem::m_bOldActive");
static_assert(offsetof(C_ParticleSystem, m_hSnapshot) == 0xb70, "C_ParticleSystem::m_hSnapshot");
static_assert(sizeof(C_ParticleSystem) == 2936, "C_ParticleSystem size");
