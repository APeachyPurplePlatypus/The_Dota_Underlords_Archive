#pragma once
// CDAC_NPC::AddNewModifier: the inline wrapper around CDAC_ModifierManager::AddNewModifier that shipped code expands
// into its callers (out-of-line copy server.dll:0x2b3190, 196 B). Owner: worker i3/i3b (integration wave 2026-11-28).
// src: server.dll:0x2b3190; schema CDAC_ModifierManager::m_iLockRefCount (+0x13c), CDAC_NPC +0x440 (manager),
//      schema CBaseEntity::m_bIsDACNPC (+0x20b); CDAC_Modifier slots 8 / 33 / 74 (IsDebuff / GetDuration / SetDuration).
#include "server_entities.h"
#include "dac_modifier.h"
#include "server_dac_underlord_thinker.h"
#include "tier1/keyvalues.h"

inline CDAC_Modifier* CDAC_NPC::AddNewModifier(CBaseEntity* pCaster, CDAC_Ability* pAbility, const char* pszModifierName,
                                               KeyValues* pKV, bool bIgnoreStatusResist)
{
    m_pModifierManager->m_iLockRefCount++;
    CDAC_Modifier* pModifier = m_pModifierManager->AddNewModifier(pCaster, pAbility, pszModifierName, pKV);
    if (m_pModifierManager->m_iLockRefCount > 0)
        m_pModifierManager->m_iLockRefCount--;
    if (pModifier && pModifier->IsDebuff() && !bIgnoreStatusResist) {
        float flDuration = pModifier->GetDuration();
        if (flDuration > 0.0f) {
            CDAC_NPC* pCasterNPC = nullptr;
            if (pCaster && pCaster->m_bIsDACNPC)
                pCasterNPC = static_cast<CDAC_NPC*>(pCaster);
            flDuration = GetStatusResistedDuration(flDuration, pCasterNPC);
            pModifier->SetDuration(flDuration, true);
        }
    }
    return pModifier;
}
