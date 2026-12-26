// src: RTTI (CDAC_Modifier_PurePainExtraArmor, CDAC_Modifier_HuntingHat,
//            CDAC_Modifier_WildAlliance_Bonus, CDAC_Modifier_BigTimeContract,
//            CDAC_Modifier_ReplaceSynergy, CDAC_Modifier_Enigma_Primordial_Bonus,
//            CDAC_Modifier_Inventor_Delayed_Explosion, CDAC_Modifier_FacelessVoid_Chronocube,
//            CDAC_Modifier_Shaman_Hop in server.dll).
// Reconstructed Source 2 server DAC modifier lifecycle methods (9 functions, 1,340 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`).

#include "source2/server_dac_modifier_lifecycle_ops.h"

using DACJullHappyHourDetail::KVGetFloat;
using DACJullHappyHourDetail::KVGetInt;
using DACJullHappyHourDetail::KVGetPtr;
using DACJullHappyHourDetail::KVGetString;
using DACJullHappyHourDetail::LookupModifierDACNPC;
using DACJullHappyHourDetail::MakeModifierRefHandle;
using DACJullHappyHourDetail::ParseSynergyKeyword;

// server.dll:0x35bcf0 (252 B)
void CDAC_Modifier_PurePainExtraArmorOps::OnCreated(KeyValues* pKV) {
    CDAC_NPC* pCaster = LookupModifierDACNPC(m_hCaster);
    m_nExtraArmor = KVGetInt(pKV, "armor_per_level", 0) * pCaster->m_nRank;
    CBaseEntity* pTarget = static_cast<CBaseEntity*>(KVGetPtr(pKV, "target", nullptr));
    m_hTarget = MakeModifierRefHandle(pTarget);
}

// server.dll:0x2715c0 (171 B)
void CDAC_Modifier_HuntingHatOps::OnCreated(KeyValues* pKV) {
    m_nSynergyPriority = KVGetInt(pKV, "synergy_priority", 0);
    m_nAttackSpeed = KVGetInt(pKV, "attack_speed", 0);
    m_nGold = KVGetInt(pKV, "gold", 0);
    m_nPercentGold = KVGetInt(pKV, "percent_gold", 0);
    m_nSynergyKeyword = ParseSynergyKeyword(KVGetString(pKV, "add_synergy_on_equip", "", nullptr, 0));
}

// server.dll:0x311170 (154 B)
void CDAC_Modifier_WildAlliance_BonusOps::OnCreated(KeyValues* pKV) {
    const char* pszName = KVGetString(pKV, "modifier_name", nullptr, nullptr, 0);
    Server_UtlStringSet(&m_strModName, pszName);
    void* pMem = Server_KVAlloc(0x14);
    KeyValues* pNewKV = nullptr;
    if (pMem) {
        const char* pszKey = m_strModName.m_pString ? m_strModName.m_pString : "";
        pNewKV = Server_KVConstruct(pMem, pszKey);
    }
    m_pCachedKV = pNewKV;
    Server_KVCopySubkeys(pKV, pNewKV);
}

// server.dll:0x22a100 (147 B)
void CDAC_Modifier_BigTimeContractOps::OnCreated(KeyValues* pKV) {
    m_nDefensiveHealthBonus = KVGetInt(pKV, "defensive_health_bonus", 0);
    m_nOffensiveDamage = KVGetInt(pKV, "offensive_damage", 0);
    m_nSynergyPriority = KVGetInt(pKV, "synergy_priority", 0);
    m_nSynergyKeyword = ParseSynergyKeyword(KVGetString(pKV, "add_synergy_on_equip", "", nullptr, 0));
}

// server.dll:0x24f2b0 (147 B)
void CDAC_Modifier_ReplaceSynergyOps::OnCreated(KeyValues* pKV) {
    m_nSynergyPriority = KVGetInt(pKV, "synergy_priority", 0);
    m_nKeywordToAdd = ParseSynergyKeyword(KVGetString(pKV, "keyword_to_add", "", nullptr, 0));
    m_nKeywordToRemove = ParseSynergyKeyword(KVGetString(pKV, "keyword_to_remove", "", nullptr, 0));
}

// server.dll:0x14b530 (138 B)
void CDAC_Modifier_Enigma_Primordial_BonusOps::WriteTooltip(KeyValues* pKV, int32_t nStacks) {
    Server_KVSetInt(pKV, "damage", nStacks * m_nDamage);
    Server_KVSetFloat(pKV, "malefice_duration", static_cast<float>(nStacks) * m_flMaleficeDuration);
    Server_KVSetFloat(pKV, "tick_rate", m_flTickRate);
    Server_KVSetFloat(pKV, "stun_duration", m_flStunDuration);
}

// server.dll:0x33e380 (138 B)
void CDAC_Modifier_Inventor_Delayed_ExplosionOps::OnCreated(KeyValues* pKV) {
    m_nDamageHpPct = KVGetInt(pKV, "damage_hp_pct", 0);
    m_flMinDelay = KVGetFloat(pKV, "min_delay", 0.0f);
    m_flMaxDelay = KVGetFloat(pKV, "max_delay", 0.0f);
    m_flThinkInterval = RandomFloat(m_flMinDelay, m_flMaxDelay);
    m_flThinkTimeAccumulator = 0.0f;
}

// server.dll:0x13c3f0 (135 B)
void CDAC_Modifier_FacelessVoid_ChronocubeOps::OnDestroy() {
    CDAC_NPC** pCur = m_vecFrozen.Base();
    CDAC_NPC** pEnd = pCur + m_vecFrozen.Count();
    while (pCur != pEnd) {
        CDAC_NPC* pCaster = Server_ModifierGetCasterHelper(this);
        Server_UnitRemoveModifierByName(*pCur, "modifier_faceless_void_chronocube_freeze", pCaster);
        ++pCur;
    }
    m_vecFrozen.m_Size = 0;
}

// server.dll:0x2432a0 (66 B)
void CDAC_Modifier_Shaman_HopOps::OnCreated(KeyValues* pKV) {
    m_flJumpHeight = 100.0f;
    Server_WolfLeapOnCreated(this, pKV);
    m_nHops = KVGetInt(pKV, "hops", 0);
}
