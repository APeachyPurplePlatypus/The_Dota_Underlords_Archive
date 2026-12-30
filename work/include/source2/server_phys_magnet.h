#pragma once
// src: RTTI (.?AVCPhysMagnet@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CPhysMagnet 0x830 [12 fields], base CBaseAnimating 0x7a0);
//      str ("Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CPhysMagnet header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" __declspec(dllimport) const char* V_GetFileExtension(const char* pszPath);
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

class IPhysMagnetPrecacher {
public:
    virtual void Pm0();
    virtual void Pm1();
    virtual void AddParticleSystem(const char* pszName); // slot 2 (+0x10)
    virtual void Pm3();
    virtual void Pm4();
    virtual bool IsComplete(); // slot 5 (+0x28)
};

struct CPhysMagnetPrecacheContext {
    void* m_pKV;                        // +0x00
    void* m_pReserved08;                // +0x08
    IPhysMagnetPrecacher* m_pPrecacher; // +0x10
};

struct CPhysMagnetEntitySystem {
    uint8_t m_OpaquePrefix[0x08];       // +0x00..+0x08 // RULE-EXCEPTION: filler-member, opaque CEntitySystem header before m_pPrecacher (+0x08)
    IPhysMagnetPrecacher* m_pPrecacher; // +0x08
};
static_assert(offsetof(CPhysMagnetEntitySystem, m_pPrecacher) == 0x08, "CPhysMagnetEntitySystem::m_pPrecacher");

extern CPhysMagnetEntitySystem* g_pPhysMagnetEntitySystem; // src: server.dll:0x12538a0

void Server_PhysMagnetPrecacheModel(CBaseEntity* pSelf, CPhysMagnetPrecacheContext* pCtx, const char* pszModel, uint32_t nFlags); // src: server.dll:0x3abac0
void Server_PhysMagnetBasePrecache(CBaseEntity* pSelf, CPhysMagnetPrecacheContext* pCtx); // src: server.dll:0xb19690
void Server_PhysMagnetDetachAll(CBaseAnimating* pSelf);                                   // src: server.dll:0x8d6b20
void Server_PhysMagnetGlowDestroy(void* pGlowProp, bool bFlag);                           // src: server.dll:0x865140
void Server_PhysMagnetBaseUpdateOnRemove(CBaseEntity* pSelf);                             // src: server.dll:0x7d5ab0

// ---- CPhysMagnet (schema server.dll.json: sizeof 0x830, 12 fields, base CBaseAnimating 0x7a0) ----
class CPhysMagnet : public CBaseAnimating {
public:
    // slot 253 (+0x7e8) GetParticleEffectName is a CBaseAnimating slot (server_entities.h)

    void Precache(CPhysMagnetPrecacheContext* pCtx); // server.dll:0x8c0340 (187 B)
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x8d5a10 (747 B)
    void UpdateOnRemove();                           // server.dll:0x8d59d0 (57 B)

    CEntityOutput m_OnMagnetAttach;   // +0x7a0
    CEntityOutput m_OnMagnetDetach;   // +0x7c8
    float m_massScale;                // +0x7f0
    float m_forceLimit;               // +0x7f4
    float m_torqueLimit;              // +0x7f8
    CUtlVectorRaw m_MagnettedEntities;// +0x800
    bool m_bActive;                   // +0x818
    bool m_bHasHitSomething;          // +0x819
    float m_flTotalMass;              // +0x81c
    float m_flRadius;                 // +0x820
    float m_flNextSuckTime;           // +0x824
    int32_t m_iMaxObjectsAttached;    // +0x828
};
static_assert(offsetof(CPhysMagnet, m_OnMagnetAttach) == 0x7a0, "CPhysMagnet::m_OnMagnetAttach");
static_assert(offsetof(CPhysMagnet, m_MagnettedEntities) == 0x800, "CPhysMagnet::m_MagnettedEntities");
static_assert(offsetof(CPhysMagnet, m_bActive) == 0x818, "CPhysMagnet::m_bActive");
static_assert(offsetof(CPhysMagnet, m_iMaxObjectsAttached) == 0x828, "CPhysMagnet::m_iMaxObjectsAttached");
static_assert(sizeof(CPhysMagnet) == 0x830, "CPhysMagnet size");
