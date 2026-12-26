// src: RTTI (CDAC_Modifier_Synergy_Fallen_DamageBuff, CDAC_Modifier_Primordial_Slow in server.dll).
// Reconstructed Source 2 server DAC modifier OnCreated methods (2 functions, 302 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include`).

#include "source2/server_dac_modifier_extra_ops.h"

using DACBatriderNapalmDetail::CParticleCreateDesc;
using DACBatriderNapalmDetail::g_pDACParticleManager;
using DACBatriderNapalmDetail::IDACParticleManager;
using DACJullHappyHourDetail::KVGetInt;
using DACJullHappyHourDetail::LookupModifierDACNPC;

static inline int32_t CreateModifierParticle(IDACParticleManager* pMgr, const char* pszName, int32_t nAttachType, CBaseEntity* pEntity) {
    CParticleCreateDesc desc;
    desc.m_pszParticleName = pszName;
    desc.m_nAttachType = nAttachType;
    desc.m_pEntity = pEntity;
    desc.m_pFilter = nullptr;
    desc.m_pEntityForModifiers = nullptr;
    desc.m_nTeamBehavior = 0;
    desc.m_bApplyVoiceBanRules = false;
    int32_t nIdx = pMgr->m_nNextIndex++;
    pMgr->CreateParticle(nIdx, desc);
    return nIdx;
}

// server.dll:0x34abd0 (59 B)
void CDAC_Modifier_Synergy_Fallen_DamageBuffOps::OnCreated(KeyValues* pKV) {
    if (pKV) {
        m_nBonusDamagePct = KVGetInt(pKV, "bonus_damage_pct", 0);
    }
    IncrementStackCount();
}

// server.dll:0x33d780 (243 B)
void CDAC_Modifier_Primordial_SlowOps::OnCreated(KeyValues* pKV) {
    CDAC_NPC* pParent = LookupModifierDACNPC(m_hParent);
    int32_t nIdx = CreateModifierParticle(
        g_pDACParticleManager,
        "particles/gameplay/synergy/primordial/primordial_slow.vpcf",
        1,
        pParent);
    g_pDACParticleManager->ReleaseParticleIndex(nIdx);
    m_nSlowAttackSpeed = KVGetInt(pKV, "slow_attack_speed", 0);
}
