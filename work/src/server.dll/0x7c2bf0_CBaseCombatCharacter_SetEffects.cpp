// src: RTTI .?AVCBaseCombatCharacter@@ / .?AVCBasePlayer@@ slot 196 (declared as SetEffects in server_entities.h): the
//      effects of the character are passed on to its wearables.
#include "source2/server_character_effect_ops.h"
#include "source2/server_entity_effects.h"
#include "source2/server_entity_handle_lookup.h"

// guess: name (the member is declared untyped)
inline CUtlVector<CBaseHandle>& Wearables(CBaseCombatCharacter* pCharacter) {
    return reinterpret_cast<CUtlVector<CBaseHandle>&>(pCharacter->m_hMyWearables);
}

// server.dll:0x7c2bf0 (267 B)
void CBaseCombatCharacterEffectOps::SetEffects(int nEffects) {
    if (m_fEffects != nEffects) {
        NetworkStateChanged(offsetof(CBaseEntity, m_fEffects), -1, ChangeAccessorFieldPathIndex_t());
        m_fEffects = nEffects;
    }
    for (int i = Wearables(this).Count() - 1; i >= 0; i--) {
        CBaseEntity* pWearable = EntityInstanceFromHandle(g_pEntityList, Wearables(this)[i]);
        if (pWearable && nEffects != pWearable->m_fEffects) {
            pWearable->SetEffects(nEffects);
            ::DispatchUpdateTransmitState(pWearable);
        }
    }
}
