#pragma once
// src: RTTI (.?AVCSimplePhysicsProp@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CBaseProp 0x7e0 [4 fields], CSimplePhysicsProp 0x7e0 [0 fields], base CBaseAnimating 0x7a0);
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Standalone Source 2 server CSimplePhysicsProp header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"

extern "C" {
__declspec(dllimport) const char* V_GetFileExtension(const char* pPath);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class ISimplePropPrecacher {
public:
    virtual void Sp0(); virtual void Sp1();
    virtual void AddParticleSystem(const char* pszName); // slot 2 (+0x10)
    virtual void Sp3(); virtual void Sp4();
    virtual bool IsComplete();                           // slot 5 (+0x28)
};

struct CSimplePropPrecacheCtx {
    uint8_t m_Opaque00[0x10];            // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque CEntityPrecacheContext prefix before m_pPrecacher (+0x10)
    ISimplePropPrecacher* m_pPrecacher;  // +0x10
};
static_assert(offsetof(CSimplePropPrecacheCtx, m_pPrecacher) == 0x10, "CSimplePropPrecacheCtx::m_pPrecacher");

struct CSimplePropEntitySystem {
    void* m_pReserved00;                 // +0x00
    ISimplePropPrecacher* m_pPrecacher;  // +0x08
};
static_assert(offsetof(CSimplePropEntitySystem, m_pPrecacher) == 0x08, "CSimplePropEntitySystem::m_pPrecacher");

extern CSimplePropEntitySystem* g_pSimplePropEntitySystem; // src: server.dll:0x12538a0

void Server_SimplePropBaseModelPrecache(CBaseModelEntity* pSelf, CSimplePropPrecacheCtx* pCtx, const char* pszFallback, int32_t nFlags); // src: server.dll:0x3abac0
void Server_SimplePropEntityPrecache(CEntityInstance* pSelf, CSimplePropPrecacheCtx* pCtx);                                              // src: server.dll:0xb19690

// ---- CSimplePhysicsProp (schema server.dll.json: sizeof 0x7e0, base CBaseProp [4 fields] : CBaseAnimating 0x7a0) ----
class CSimplePhysicsProp : public CBaseAnimating {
public:
    // slot 253 (+0x7e8) GetParticleEffectName is a CBaseAnimating slot (server_entities.h)

    void Precache(CSimplePropPrecacheCtx* pCtx);                                                // server.dll:0x708a80 (191 B)
    void Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int32_t useType, float flValue);    // server.dll:0x8733a0 (69 B)
    uint32_t GetHierarchyTransmitFlagsImpl();                                                   // server.dll:0x8c0400 (114 B)

    uint32_t m_bModelOverrodeBlockLOS;        // +0x7a0 (CBaseProp)
    int32_t m_iShapeType;                     // +0x7a4 (CBaseProp)
    uint32_t m_bConformToCollisionBounds;     // +0x7a8 (CBaseProp)
    uint8_t m_mPreferredCatchTransform[52];   // +0x7ac..+0x7e0 (CBaseProp)
};
static_assert(offsetof(CSimplePhysicsProp, m_bModelOverrodeBlockLOS) == 0x7a0, "CSimplePhysicsProp::m_bModelOverrodeBlockLOS");
static_assert(offsetof(CSimplePhysicsProp, m_iShapeType) == 0x7a4, "CSimplePhysicsProp::m_iShapeType");
static_assert(offsetof(CSimplePhysicsProp, m_bConformToCollisionBounds) == 0x7a8, "CSimplePhysicsProp::m_bConformToCollisionBounds");
static_assert(offsetof(CSimplePhysicsProp, m_mPreferredCatchTransform) == 0x7ac, "CSimplePhysicsProp::m_mPreferredCatchTransform");
static_assert(sizeof(CSimplePhysicsProp) == 0x7e0, "CSimplePhysicsProp size");
