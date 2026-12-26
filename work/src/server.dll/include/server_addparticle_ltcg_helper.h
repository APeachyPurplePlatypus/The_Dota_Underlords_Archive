#pragma once
// Private LTCG helper for server.dll CDAC_Modifier::AddParticle (0x2a3a20) caller waves.
// Defining CDAC_Modifier::AddParticle alongside its callers under /GL lets MSVC
// constant-propagate bDestroyImmediately = false (dropping dead r8b at call sites).
// Only parked drafts in work/nearmiss use this header.
#include "source2/server_entities.h"
#include "source2/dac_modifier.h"
#include "source2/server_dac_particlemgr.h"
#include "source2/tier1/keyvalues.h"
#include "dac_modifier_events.h"

CConcreteEntityListView* g_pEntityList = nullptr;
void CDAC_Modifier::AddParticle(int32_t nIndex, bool bDestroyImmediately, bool bStatusEffect,
                                int32_t nPriority, bool bHeroEffect, bool bOverheadEffect)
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

static inline int32_t CreateParticleWithModifierEntity(
    CGameParticleManager* pMgr, const char* pszName, int32_t nAttachType,
    CBaseEntity* pEntity, CBaseEntity* pEntityForModifiers)
{
    return pMgr->CreateParticle(
        CDACParticleCreateInfo(pszName, nAttachType, pEntity, nullptr, pEntityForModifiers));
}
