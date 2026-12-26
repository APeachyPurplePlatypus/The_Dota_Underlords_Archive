// src: RTTI (.?AVCDAC_Modifier_HypeBreaker@@, .?AVCDAC_Modifier_QuellingBlade@@,
//            .?AVCDAC_Modifier_Inventor_Delayed_Explosion@@, .?AVCDAC_Lich_Mana_Increase@@,
//            .?AVCDAC_Modifier_WildAlliance_Wrath@@, .?AVCDAC_Modifier_Tutorial_Buff@@ in server.dll);
//      reads frozen server_dac_modifier_jull_happyhour.h read-only.
// Reconstructed Source 2 server CDAC_Modifier subclass leaf methods (7 RVAs / 277 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, /Iwork/include, 0 /d2*).

#include "source2/server_dac_modifier_leaves.h"

using namespace ServerDACModLeavesDetail;

// server.dll:0x2531a0 (26 B) - CDAC_Modifier_HypeBreaker::UpdateHypeBreakerState
void CDAC_Modifier_HypeBreakerOps::UpdateHypeBreakerState() {
    m_bHypeActive = HypeBreakerComputeFlag(this);
}

// server.dll:0x2838c0 (27 B) - CDAC_Modifier_QuellingBlade::RefreshQuellingTarget
void CDAC_Modifier_QuellingBladeOps::RefreshQuellingTarget() {
    m_pBladeTarget = QuellingBladeLookupState(this);
}

// server.dll:0x33e410 (29 B) - CDAC_Modifier_Inventor_Delayed_Explosion::OnIntervalThink
void CDAC_Modifier_InventorDelayedExplosionOps::OnIntervalThink() {
    InventorTriggerExplosion(this);
    ModifierDestroySelf(this, false);
}

// server.dll:0x14c8e0 (42 B) - CDAC_Lich_Mana_Increase::OnCreated
void CDAC_Lich_Mana_IncreaseOps::OnCreated(KeyValues* pKV) {
    m_nBonusManaPercent = DACJullHappyHourDetail::KVGetInt(pKV, "bonus_mana_percent", 0);
}

// server.dll:0x314410 (49 B) - CDAC_Modifier_WildAlliance_Wrath::OnCreated
void CDAC_Modifier_WildAlliance_WrathOps::OnCreated(KeyValues* pKV) {
    m_nWrathID = DACJullHappyHourDetail::KVGetInt(pKV, "wrath_id", 0);
    WildAllianceUpdateWrath(this);
}

// server.dll:0x314450 (54 B) - CDAC_Modifier_WildAlliance_Wrath::OnRefresh
void CDAC_Modifier_WildAlliance_WrathOps::OnRefresh(KeyValues* pKV) {
    if (pKV) {
        m_nWrathID = DACJullHappyHourDetail::KVGetInt(pKV, "wrath_id", 0);
    }
    WildAllianceUpdateWrath(this);
}

// server.dll:0x29c940 (50 B) - CDAC_Modifier_Tutorial_Buff::OnCreated
void CDAC_Modifier_Tutorial_BuffOps::OnCreated(KeyValues* pKV) {
    if (pKV) {
        m_nIncomingDamagePct = static_cast<int32_t>(
            DACJullHappyHourDetail::KVGetFloat(pKV, "incomming_damage_percentage", 0.0f));
    }
}
