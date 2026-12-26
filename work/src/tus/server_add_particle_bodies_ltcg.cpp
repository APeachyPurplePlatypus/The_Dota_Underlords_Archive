// src: public Dota CDOTA_Buff::AddParticle (argument order); handler slots 77 to 83 of CDAC_Modifier
// CDAC_Modifier::AddParticle and the function that passes its varying arguments, for the groups of their callers. The shipped calls do not pass
// bDestroyImmediately and the body stores false for it.
#include "source2/server_dac_gamerules_w20.h"
#include "source2/server_game_particle_manager_system.h"
#include "source2/tier1/keyvalues.h"
#include "../server.dll/include/dac_modifier_events.h"

// src: server.dll:0x11f6948, registered by 0x62460. The manager pointer is a member of this object; without the object the link drops the `this` argument of 0x725f60.
CGameParticleManagerSystem g_GameParticleManagerSystem;

// server.dll:0x2a3a20 (371 B)
void CDAC_Modifier::AddParticle(int32_t nIndex, bool bDestroyImmediately, bool bStatusEffect, int32_t nPriority, bool bHeroEffect, bool bOverheadEffect)
{
    for (int i = 0; i < m_iParticles.Count(); ++i) {
        if (nIndex == m_iParticles[i].m_nParticleIndex)
            return;
    }
    CDACModifierParticle entry;
    entry.m_bHeroEffect = bHeroEffect;
    entry.m_bOverheadEffect = bOverheadEffect;
    entry.m_nPriority = nPriority;
    entry.m_nParticleIndex = nIndex;
    entry.m_bDestroyImmediately = bDestroyImmediately;
    entry.m_bStatusEffect = bStatusEffect;
    m_iParticles.AddToTail(entry);
}

// server.dll:0x2a34a0 (968 B, not matching: the registers of the effect name and of the entity list are swapped in the first block)
void CDAC_Modifier::CreateModifierParticles()
{
    const char* pszEffect = GetEffectName();
    if (pszEffect && *pszEffect) {
        CDACParticleCreateInfo info;
        CBaseEntity* pCaster = GetModifierCaster(this);
        CBaseEntity* pParent = GetModifierParent(this);
        CGameParticleManager* pManager = GameParticleManager();
        info.m_pszParticleName = pszEffect;
        info.m_nAttachType = GetEffectAttachType();
        info.m_pEntity = pParent;
        info.m_pFilter = nullptr;
        info.m_pEntityForModifiers = pCaster;
        info.m_nTeamBehavior = 0;
        info.m_bApplyVoiceBanRules = false;
        ParticleIndex_t nFX = pManager->CreateParticle(info);
        AddParticle(nFX.m_Data, false, false, -1, false, ShouldUseOverheadOffset());
    }

    const char* pszStatusEffect = GetStatusEffectName();
    if (pszStatusEffect && *pszStatusEffect) {
        int32_t nPriority = StatusEffectPriority();
        CBaseEntity* pCaster = GetModifierCaster(this);
        CBaseEntity* pParent = GetModifierParent(this);
        ParticleIndex_t nFX = GameParticleManager()->CreateParticle(CDACParticleCreateInfo(pszStatusEffect, 2, pParent, nullptr, pCaster));
        AddParticle(nFX.m_Data, false, true, nPriority, false, false);
    }

    const char* pszHeroEffect = GetHeroEffectName();
    if (pszHeroEffect && *pszHeroEffect) {
        int32_t nPriority = HeroEffectPriority();
        CBaseEntity* pCaster = GetModifierCaster(this);
        CBaseEntity* pParent = GetModifierParent(this);
        ParticleIndex_t nFX = GameParticleManager()->CreateParticle(CDACParticleCreateInfo(pszHeroEffect, 2, pParent, nullptr, pCaster));
        AddParticle(nFX.m_Data, false, false, nPriority, true, false);
    }
}
