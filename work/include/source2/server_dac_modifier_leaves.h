#pragma once
// src: RTTI (.?AVCDAC_Modifier_HypeBreaker@@, .?AVCDAC_Modifier_QuellingBlade@@,
//            .?AVCDAC_Modifier_Inventor_Delayed_Explosion@@, .?AVCDAC_Lich_Mana_Increase@@,
//            .?AVCDAC_Modifier_WildAlliance_Wrath@@, .?AVCDAC_Modifier_Tutorial_Buff@@ in server.dll);
//      str ("bonus_mana_percent", "wrath_id", "incomming_damage_percentage");
//      reads frozen server_dac_modifier_jull_happyhour.h read-only.
// Standalone Source 2 server CDAC_Modifier subclass leaf operations header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_dac_modifier_jull_happyhour.h"

namespace ServerDACModLeavesDetail {

bool HypeBreakerComputeFlag(CDAC_Modifier* pSelf);              // src: server.dll:0x2535f0
void* QuellingBladeLookupState(CDAC_Modifier* pSelf);           // src: server.dll:0x283b00
void InventorTriggerExplosion(CDAC_Modifier* pSelf);            // src: server.dll:0x33e430
void ModifierDestroySelf(CDAC_Modifier* pSelf, bool bForce);    // src: server.dll:0x2a2d00
void WildAllianceUpdateWrath(CDAC_Modifier* pSelf);             // src: server.dll:0x314490

} // namespace ServerDACModLeavesDetail

class CDAC_Modifier_HypeBreakerOps : public CDAC_Modifier {
public:
    void UpdateHypeBreakerState(); // server.dll:0x2531a0 (26 B)

    int32_t m_nHypeState;          // +0x840
    bool m_bHypeActive;            // +0x844
};
static_assert(offsetof(CDAC_Modifier_HypeBreakerOps, m_bHypeActive) == 0x844, "HypeBreakerOps::m_bHypeActive");

class CDAC_Modifier_QuellingBladeOps : public CDAC_Modifier {
public:
    void RefreshQuellingTarget();  // server.dll:0x2838c0 (27 B)

    uint64_t m_nBladeMeta;         // +0x840
    void* m_pBladeTarget;          // +0x848
};
static_assert(offsetof(CDAC_Modifier_QuellingBladeOps, m_pBladeTarget) == 0x848, "QuellingBladeOps::m_pBladeTarget");

class CDAC_Modifier_InventorDelayedExplosionOps : public CDAC_Modifier {
public:
    void OnIntervalThink();        // server.dll:0x33e410 (29 B)
};
static_assert(sizeof(CDAC_Modifier_InventorDelayedExplosionOps) == sizeof(CDAC_Modifier), "InventorExplosionOps size");

class CDAC_Lich_Mana_IncreaseOps : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x14c8e0 (42 B)

    int32_t m_nBonusManaPercent;    // +0x840
};
static_assert(offsetof(CDAC_Lich_Mana_IncreaseOps, m_nBonusManaPercent) == 0x840, "LichManaOps::m_nBonusManaPercent");

class CDAC_Modifier_WildAlliance_WrathOps : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x314410 (49 B)
    void OnRefresh(KeyValues* pKV); // server.dll:0x314450 (54 B)

    int32_t m_nWrathID;             // +0x840
};
static_assert(offsetof(CDAC_Modifier_WildAlliance_WrathOps, m_nWrathID) == 0x840, "WildAllianceWrathOps::m_nWrathID");

class CDAC_Modifier_Tutorial_BuffOps : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV); // server.dll:0x29c940 (50 B)

    int32_t m_nIncomingDamagePct;   // +0x840
};
static_assert(offsetof(CDAC_Modifier_Tutorial_BuffOps, m_nIncomingDamagePct) == 0x840, "TutorialBuffOps::m_nIncomingDamagePct");
