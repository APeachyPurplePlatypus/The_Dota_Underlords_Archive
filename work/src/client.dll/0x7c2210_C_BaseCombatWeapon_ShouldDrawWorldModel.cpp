// src: RTTI .?AVC_BaseCombatWeapon@@; schema C_BaseCombatWeapon (m_hOwner +0x8a0, m_iState +0x8c8, m_pWorldModelClone +0x968)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"

static const int32_t WEAPON_IS_ACTIVE = 2; // src: public SDK basecombatweapon_shared.h

// Local non-virtual extension matching client.dll:0x7c2210 without modifying shared headers.
class C_BaseCombatWeaponModelDraw : public C_BaseCombatWeapon {
public:
    // src: guess - returns whether weapon model should draw based on owner and clone state (client.dll:0x7c2210, 187 B)
    bool ShouldDrawWorldModel();
};

// client.dll:0x7c2210 (187 B)
bool C_BaseCombatWeaponModelDraw::ShouldDrawWorldModel() {
    C_BaseEntity* pOwner = GameEntityFromHandle(m_hOwner);
    if (!pOwner) {
        return true;
    }
    C_BaseEntity* pTarget = static_cast<C_BaseEntity*>(pOwner->IsVisiblePointTarget());
    if (!pTarget || !pTarget->IsPlayer()) {
        return true;
    }
    if (m_pWorldModelClone != nullptr) {
        return false;
    }
    return m_iState == WEAPON_IS_ACTIVE;
}
