// src: RTTI (.?AVCSimplePhysicsProp@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_simple_physics_prop.h);
//      str ("models/dev/error.vmdl", "Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CSimplePhysicsProp methods (3 RVAs / 374 B):
//   Precache (0x708a80, 191 B), Use (0x8733a0, 69 B),
//   GetHierarchyTransmitFlagsImpl (0x8c0400, 114 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_simple_physics_prop.h"

// server.dll:0x708a80 (191 B)
void CSimplePhysicsProp::Precache(CSimplePropPrecacheCtx* pCtx) {
    Server_SimplePropBaseModelPrecache(this, pCtx, "models/dev/error.vmdl", 0);
    Server_SimplePropEntityPrecache(this, pCtx);
    const char* pszEffect = GetParticleEffectName();
    if (pszEffect && pszEffect[0] != '\0') {
        ISimplePropPrecacher* pPrecacher = pCtx->m_pPrecacher;
        if (!pPrecacher) {
            pPrecacher = g_pSimplePropEntitySystem->m_pPrecacher;
        }
        if (!pPrecacher->IsComplete()) {
            if (V_GetFileExtension(pszEffect) || V_GetFileExtension(pszEffect)) {
                pPrecacher->AddParticleSystem(pszEffect);
            } else {
                Warning("Attempted to find unknown particle system \"%s\"\n", pszEffect);
            }
        }
    }
    AnimSlot220();
}

// server.dll:0x8733a0 (69 B)
void CSimplePhysicsProp::Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int32_t useType, float flValue) {
    (void)pCaller;
    (void)useType;
    (void)flValue;
    if (pActivator && pActivator->IsPlayer()) {
        static_cast<CSimplePropPlayer*>(pActivator)->PickupObject(this, true, nullptr);
    }
}

namespace {
inline uint32_t SimpleProp_GetBaseHierarchyTransmitFlags(CBaseEntity* pSelf) {
    CGameSceneNode* pParent = pSelf->m_pGameSceneNode->m_pParent;
    if (pParent && pParent->m_pOwner) {
        CBaseEntity* pOwner = static_cast<CBaseEntity*>(pParent->m_pOwner);
        uint32_t nFlags = pOwner->GetHierarchyTransmitFlags() & 0x8Fu;
        if (pOwner->IsPlayer()) {
            return nFlags | 0x80u;
        }
        return nFlags;
    }
    return 0x80u;
}
} // namespace

// server.dll:0x8c0400 (114 B)
uint32_t CSimplePhysicsProp::GetHierarchyTransmitFlagsImpl() {
    return SimpleProp_GetBaseHierarchyTransmitFlags(this) | 0x40000000u;
}
