// src: RTTI .?AVC_BaseCombatWeapon@@ slot 406 (+0xcb0, ShouldDrawWorldModelClone in client_entities.h);
//      schema C_BaseCombatWeapon (m_hOwner +0x8a0, m_iWorldModelIndex +0x8c0, m_iState +0x8c8)
//      and C_BaseEntity::m_fEffects (+0x3b0, EF_NODRAW = 0x20).
#include "source2/client_entities.h"
#include "source2/game_entity_of_handle.h"

extern C_BasePlayer* g_pLocalPlayer; // src: client.dll:0x11622d8

static const int32_t WEAPON_IS_ACTIVE = 2; // src: public SDK basecombatweapon_shared.h

static inline bool IsNoDraw(const C_BaseEntity* pEntity) {
    return ((pEntity->m_fEffects >> 5) & 1u) != 0;
}

// client.dll:0x7c20f0 (247 B)
bool C_BaseCombatWeapon::ShouldDrawWorldModelClone() {
    if (m_iWorldModelIndex == 0) {
        return false;
    }
    if (IsNoDraw(this)) {
        return false;
    }
    C_BaseEntity* pOwner = GameEntityOfHandle<C_BaseEntity>(m_hOwner);
    if (!pOwner) {
        return true;
    }
    C_BaseEntity* pTarget = static_cast<C_BaseEntity*>(pOwner->IsVisiblePointTarget());
    if (!pTarget) {
        return true;
    }
    bool bActive = (m_iState == WEAPON_IS_ACTIVE);
    C_BasePlayer* pLocal = g_pLocalPlayer;
    if (pTarget == pLocal) {
        if (!bActive || !pLocal->ShouldDrawLocalPlayer()) {
            return false;
        }
        return true;
    }
    if (!pTarget->IsPlayer()) {
        return true;
    }
    return bActive;
}
