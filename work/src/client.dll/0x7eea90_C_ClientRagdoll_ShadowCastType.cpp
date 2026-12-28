// src: RTTI (.?AVC_ClientRagdoll@@ in client.dll, vtable 0xe73588 slot 98: client.dll:0x7eea90);
//      public Source SDK 2013 game/client/c_clientragdoll.cpp C_ClientRagdoll::ShadowCastType
//      and game/client/c_baseanimating.cpp C_BaseAnimating::ShadowCastType (client.dll:0x5e6b70, slot 98).
// Reconstructed C_ClientRagdoll::ShadowCastType (client.dll:0x7eea90, 82 B).

#include "source2/client_client_ragdoll.h"

enum { EF_NOSHADOW = 0x10, EF_NODRAW = 0x20 }; // src: public SDK const.h
enum { SHADOWS_NONE = 0, SHADOWS_SIMPLE = 1 }; // src: public SDK engine/ivmodelrender.h ShadowType_t

// src: public SDK game/client/c_baseanimating.cpp C_BaseAnimating::ShadowCastType (client.dll:0x5e6b70, slot 98);
//      client_entities.h is frozen, so the base-class body inlined by C_ClientRagdoll::ShadowCastType lives here.
static inline uint32_t BaseAnimating_ShadowCastType(C_BaseAnimating* pEnt) {
    if (!pEnt->GetModelPtr()) {
        return SHADOWS_NONE;
    }
    return pEnt->IsEffectActive(EF_NOSHADOW | EF_NODRAW) ? SHADOWS_NONE : SHADOWS_SIMPLE;
}

// client.dll:0x7eea90 (82 B)
uint32_t C_ClientRagdoll::ShadowCastType() {
    if (IsEffectActive(EF_NOSHADOW)) {
        return SHADOWS_NONE;
    }
    if (m_bForceShadowCastType) {
        return m_forcedShadowCastType;
    }
    return BaseAnimating_ShadowCastType(this);
}
