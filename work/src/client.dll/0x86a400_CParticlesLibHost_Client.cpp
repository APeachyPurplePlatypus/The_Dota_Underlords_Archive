// src: RTTI (.?AVCParticlesLibHost_Client@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 CParticlesLibHost_Client straight-line virtual methods (6 RVAs):
//   GetSimTime (0x86a400, 66 B), GetRenderTime (0x86a450, 63 B),
//   UpdateAllEntityParticles (0x86a510, 89 B), FlushAndUpdateParticles (0x86a570, 59 B),
//   StopAllParticles (0x86a5d0, 45 B), DestroyParticleSceneObject (0x86a980, 48 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

struct CParticleTimeGlobals {
    uint64_t m_nField00;          // +0x00
    uint64_t m_nField08;          // +0x08
    float m_flSimTime;            // +0x10
    uint32_t m_nField14;          // +0x14
    uint64_t m_nField18;          // +0x18
    float m_flRenderTime;         // +0x20
    uint32_t m_nField24;          // +0x24
    void (*m_pfnSyncTime)(int);   // +0x28
    bool m_bInSimMode;            // +0x30
    bool m_bTimeLocked;           // +0x31
};
static_assert(offsetof(CParticleTimeGlobals, m_flSimTime) == 0x10, "CParticleTimeGlobals::m_flSimTime offset");
static_assert(offsetof(CParticleTimeGlobals, m_flRenderTime) == 0x20, "CParticleTimeGlobals::m_flRenderTime offset");
static_assert(offsetof(CParticleTimeGlobals, m_pfnSyncTime) == 0x28, "CParticleTimeGlobals::m_pfnSyncTime offset");
static_assert(offsetof(CParticleTimeGlobals, m_bInSimMode) == 0x30, "CParticleTimeGlobals::m_bInSimMode offset");
static_assert(offsetof(CParticleTimeGlobals, m_bTimeLocked) == 0x31, "CParticleTimeGlobals::m_bTimeLocked offset");
extern CParticleTimeGlobals* g_pParticleTimeGlobals; // src: client.dll:0x105fa28

struct CParticleSystemOwner {
    void* m_pHeader00; // +0x00
    void* m_pHeader08; // +0x08
    uint8_t m_ParticleProp; // +0x10
};

struct CParticleSystemNode {
    CParticleSystemOwner* m_pOwner; // +0x00
    void* m_pPrev;                  // +0x08
    void* m_pMeta;                  // +0x10
    CParticleSystemNode* m_pNext;   // +0x18
};
static_assert(offsetof(CParticleSystemNode, m_pNext) == 0x18, "CParticleSystemNode::m_pNext offset");
extern CParticleSystemNode* g_pActiveParticleList; // src: client.dll:0x10bec78

class IParticleSceneSystem {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual void DestroySceneObject(void* pObj); // slot 27 (+0xd8)
};
extern IParticleSceneSystem* g_pParticleSceneSystem; // src: client.dll:0x111bc60
extern void* g_pParticleSceneObj;                    // src: client.dll:0x118ea98

struct CParticleHostHelpers {
    static void FlushParticleSystems();                            // src: client.dll:0x8313c0
    static void StopParticleProperty(void* pProp);                 // src: client.dll:0xbca830
    static void UpdateParticleProperty(void* pProp);               // src: client.dll:0xbcab90
    static void UpdateEntityParticleProp(void* pProp, void* pArg); // src: client.dll:0xbc3d00
};

class CParticlesLibHost_Client {
public:
    float GetSimTime();
    float GetRenderTime();
    void UpdateAllEntityParticles(void* pArg);
    void FlushAndUpdateParticles();
    void StopAllParticles();
    void DestroyParticleSceneObject();
};

// client.dll:0x86a400 (66 B)
float CParticlesLibHost_Client::GetSimTime() {
    CParticleTimeGlobals* pGlobals = g_pParticleTimeGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    if (!pGlobals->m_bTimeLocked && !pGlobals->m_bInSimMode && pGlobals->m_pfnSyncTime) {
        pGlobals->m_pfnSyncTime(1);
    }
    return pGlobals->m_flSimTime;
}

// client.dll:0x86a450 (63 B)
float CParticlesLibHost_Client::GetRenderTime() {
    CParticleTimeGlobals* pGlobals = g_pParticleTimeGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    if (!pGlobals->m_bTimeLocked && pGlobals->m_bInSimMode && pGlobals->m_pfnSyncTime) {
        pGlobals->m_pfnSyncTime(0);
    }
    return pGlobals->m_flRenderTime;
}

// client.dll:0x86a510 (89 B)
void CParticlesLibHost_Client::UpdateAllEntityParticles(void* pArg) {
    CClientEntityIterator it(nullptr, nullptr);
    for (C_BaseEntity* pEnt = it.Next(); pEnt != nullptr; pEnt = it.Next()) {
        void* pProp = pEnt->m_Particles;
        if (pProp) {
            CParticleHostHelpers::UpdateEntityParticleProp(pProp, pArg);
        }
    }
}

// client.dll:0x86a570 (59 B)
void CParticlesLibHost_Client::FlushAndUpdateParticles() {
    CParticleHostHelpers::FlushParticleSystems();
    for (CParticleSystemNode* pNode = g_pActiveParticleList; pNode != nullptr; pNode = pNode->m_pNext) {
        CParticleHostHelpers::UpdateParticleProperty(&pNode->m_pOwner->m_ParticleProp);
    }
}

// client.dll:0x86a5d0 (45 B)
void CParticlesLibHost_Client::StopAllParticles() {
    for (CParticleSystemNode* pNode = g_pActiveParticleList; pNode != nullptr; pNode = pNode->m_pNext) {
        CParticleHostHelpers::StopParticleProperty(&pNode->m_pOwner->m_ParticleProp);
    }
}

// client.dll:0x86a980 (48 B)
void CParticlesLibHost_Client::DestroyParticleSceneObject() {
    if (g_pParticleSceneObj) {
        g_pParticleSceneSystem->DestroySceneObject(g_pParticleSceneObj);
        g_pParticleSceneObj = nullptr;
    }
}
