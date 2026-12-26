#pragma once
// src: RTTI .?AVCParticleSystem@@ (server.dll); schema (work/schemas/server.dll.json: CParticleSystem 0xa98, 13 fields,
//      base CBaseModelEntity 0x638); public Source SDK game/server/particle_system.h (member order, StopParticleSystem,
//      the three stop inputs); data description server.dll (str "InputStop" / "InputStopEndCap" / "InputDestroy").
// Owner: rt1 (registration-table lane), work/notes/shared-header-changes.md.
#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "networkvar.h"
#include "resource_strong_handle.h"

// src: server.dll:0xb19590 (same declaration as server_econ_wearable.h; the entity-is-live test the three stop inputs
//      make first). guess: name.
bool Server_WearableIsEntityActive(CBaseEntity* pSelf);

// src: Source SDK particle_system.h
enum { STOP_NORMAL = 0, STOP_DESTROY_IMMEDIATELY, STOP_PLAY_ENDCAP };

struct CEntityPrecacheContext; // work/src/server.dll/include/EntityPrecacheContext.h

// ---- CParticleSystem (schema server.dll.json: sizeof 0xa98, 13 fields, base CBaseModelEntity 0x638) ----
class CParticleSystem : public CBaseModelEntity {
public:
    typedef CParticleSystem ThisClass;

    void InputStop(inputdata_t& inputdata);       // server.dll:0x763930
    void InputDestroy(inputdata_t& inputdata);    // server.dll:0x7639b0
    void InputStopEndCap(inputdata_t& inputdata); // server.dll:0x763a30

    void Precache(CEntityPrecacheContext* pContext); // vtable slot 5 (+0x28), server.dll:0x762f60
    // src: Source SDK particle_system.cpp
    void StartParticleSystem(); // server.dll:0x763840
    void ReadControlPointEnts(); // server.dll:0x763c80 (finds the entity of every m_iszControlPointNames entry)
    void StopParticleSystem(int nStopType) {
        m_bActive = false;
        m_nStopType = nStopType;
    }

    char m_szSnapshotFileName[260];                                     // +0x638
    CNetworkVar(bool, m_bActive);                                       // +0x73c
    CNetworkVar(int, m_nStopType);                                      // +0x740
    CStrongHandle<InfoForResourceTypeIParticleSystemDefinition> m_iEffectIndex; // +0x748
    CNetworkVar(float, m_flStartTime);                                         // +0x750
    Vector m_vServerControlPoints[4];                                   // +0x754
    uint8_t m_iServerControlPointAssignments[4];                        // +0x784
    CBaseHandle m_hControlPointEnts[64];                                // +0x788
    bool m_bNoSave;                                                     // +0x888
    bool m_bStartActive;                                                // +0x889
    CUtlSymbolLarge m_iszEffectName;                                    // +0x890
    CUtlSymbolLarge m_iszControlPointNames[64];                         // +0x898
};
static_assert(offsetof(CParticleSystem, m_szSnapshotFileName) == 0x638, "CParticleSystem::m_szSnapshotFileName");
static_assert(offsetof(CParticleSystem, m_bActive) == 0x73c, "CParticleSystem::m_bActive");
static_assert(offsetof(CParticleSystem, m_nStopType) == 0x740, "CParticleSystem::m_nStopType");
static_assert(offsetof(CParticleSystem, m_iEffectIndex) == 0x748, "CParticleSystem::m_iEffectIndex");
static_assert(offsetof(CParticleSystem, m_hControlPointEnts) == 0x788, "CParticleSystem::m_hControlPointEnts");
static_assert(offsetof(CParticleSystem, m_iszEffectName) == 0x890, "CParticleSystem::m_iszEffectName");
static_assert(sizeof(CParticleSystem) == 0xa98, "CParticleSystem size");
