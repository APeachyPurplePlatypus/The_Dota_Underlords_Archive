#pragma once
// src: RTTI (.?AVCDAC_Modifier_Shadow_Demon_Purge_Slow@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CDAC_Modifier 0x840);
//      str ("Hero_ShadowDemon.DemonicPurge.Damage");
//      reads server_dac_modifier_lc_duel_ally.h read-only.
// Standalone Source 2 server CDAC_Modifier_Shadow_Demon_Purge_Slow header.

#include <stddef.h>
#include <stdint.h>

#include "server_dac_modifier_lc_duel_ally.h"

namespace DACShadowDemonPurgeDetail {

// The purge loop calls CDAC_Modifier slots 8 / 10 / 12 / 25 (IsDebuff, DestroyOnExpire, IsStunDebuff, IsPermanent),
// declared on the real class in dac_modifier.h.

struct CModifierManagerListView {
    uint64_t m_nHeader00;                       // +0x00
    uint64_t m_nHeader08;                       // +0x08
    CUtlVector<CDAC_Modifier*> m_vecModifiers; // +0x10..+0x28
};
static_assert(offsetof(CModifierManagerListView, m_vecModifiers) == 0x10, "CModifierManagerListView::m_vecModifiers");

extern void* g_pDACGameRulesPurge; // src: server.dll:0x12b5fc0

void PlayUnitSound(void* pGameRules, CDAC_NPC* pTarget, bool bFlag1, const char* pszSound, void* pArg5, bool bFlag6); // src: server.dll:0x1b4380

} // namespace DACShadowDemonPurgeDetail

// ---- CDAC_Modifier_Shadow_Demon_Purge_Slow (base CDAC_Modifier 0x840) ----
class CDAC_Modifier_Shadow_Demon_Purge_Slow : public CDAC_Modifier {
public:
    void OnIntervalThink(); // server.dll:0x158850 (361 B)
    void OnDestroy();       // server.dll:0x1589c0 (463 B)

    // modifierfunction handler (registered by the slot-75 DeclareFunctions FUN_158b90); types in dac_modifier_events.h
    CModifierFunctionResult GetModifierMoveSpeedBonus_Percentage(const CModifierParams& params); // server.dll:0x158bb0 (+0x150)

    float m_flMinSlow;      // +0x840 str "min_slow" (OnCreated FUN_158180)
    float m_flMaxSlow;      // +0x844 str "max_slow"
    int32_t m_nDamage;      // +0x848 str "damage"
};
static_assert(offsetof(CDAC_Modifier_Shadow_Demon_Purge_Slow, m_nDamage) == 0x848, "m_nDamage");
static_assert(offsetof(CDAC_Modifier_Shadow_Demon_Purge_Slow, m_flMaxSlow) == 0x844, "m_flMaxSlow");
static_assert(sizeof(CDAC_Modifier_Shadow_Demon_Purge_Slow) == 0x850, "size");
