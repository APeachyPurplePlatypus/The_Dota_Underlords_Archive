// src: RTTI (.?AVCDAC_Modifier@@ vtable 0xdba700 in server.dll: these six functions are CDAC_Modifier's own slot
//      bodies, shared by every modifier class that does not override them; formerly bound to
//      CDAC_Modifier_Jull_HappyHour, the first class found using them);
//      schema (work/schemas/server.dll.json CDAC_Modifier, enum DOTAModifierAttribute_t);
//      slot names per work/notes/dac-vtable-and-type-map.md section 1.1.
// Reconstructed Source 2 server CDAC_Modifier base methods (6 RVAs / 323 B):
//   ShouldReplicateToClient (0x0c85a0, 20 B, slot 5)
//   RemoveOnDeath           (0x0c86c0, 22 B, slot 64)
//   RemoveOnCombatEnd       (0x0c86e0, 22 B, slot 65)
//   DestroyOnExpire         (0x0c85c0, 23 B, slot 10)
//   GetRemainingTime        (0x2a3260, 83 B, slot 36)
//   GetOrigin               (0x2a3ba0, 153 B, slot 51).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_modifier_jull_happyhour.h"

// server.dll:0x0c85a0 (20 B), CDAC_Modifier slot 5
bool CDAC_Modifier::ShouldReplicateToClient() {
    return !IsHidden();
}

// server.dll:0x0c86c0 (22 B), CDAC_Modifier slot 64
bool CDAC_Modifier::RemoveOnDeath() {
    return (GetAttributes() & MODIFIER_ATTRIBUTE_KEEP_ON_DEATH) == 0;
}

// server.dll:0x0c86e0 (22 B), CDAC_Modifier slot 65
bool CDAC_Modifier::RemoveOnCombatEnd() {
    return (GetAttributes() & MODIFIER_ATTRIBUTE_PERSISTS_COMBAT_END) == 0;
}

// server.dll:0x0c85c0 (23 B), CDAC_Modifier slot 10
bool CDAC_Modifier::DestroyOnExpire() {
    return !IsPermanent();
}

// server.dll:0x2a3260 (83 B), CDAC_Modifier slot 36
float CDAC_Modifier::GetRemainingTime() {
    float flCurTime = (!gpGlobals) ? 0.0f : gpGlobals->GetCurTime();
    return m_flDieTime - flCurTime;
}

// server.dll:0x2a3ba0 (153 B), CDAC_Modifier slot 51
Vector CDAC_Modifier::GetOrigin() {
    CDAC_NPC* pParent = DACJullHappyHourDetail::LookupModifierDACNPC(m_hParent);
    CGameSceneNode* pNode = pParent->m_pGameSceneNode;
    DACJullHappyHourDetail::ModifierSceneNodeUpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}
