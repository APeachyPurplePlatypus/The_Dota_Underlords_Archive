#pragma once
// CDAC_Modifier::m_hCaster (+0x58) as a unit. src: server.dll:0x1471f0 (pair), 0xf2940 (the shipped out-of-line copy, a leaf without
// .pdata). guess: names (Dota: CDOTA_Buff::GetCaster)
// Include dac_modifier_events.h or gm1_dac_entity_lookup.h first; the two exclude each other and both have the entity list helpers.
#include "dac_modifier_handles.h"

// The caster getter reads the handle twice: once for the null test, once for the unit. Shipped code shows it in all 35 caster pairs
// (`GetCasterUnit(this)->AddNewModifier(GetCasterUnit(this), ..)`, e.g. server.dll:0x1471f0, 0xe80f4): the first lookup ends in a
// cmovne, the second in a branch; parent pairs have it the other way round. The entry index is taken anew at each use.
inline CBaseEntity* CasterEntityOfHandle(const CBaseHandle& handle)
{
    if (!handle.IsValid() || handle.m_Index == 0xfffffffeu)
        return nullptr;
    CEntityIdentity* chunk = g_pEntityList->m_pChunks[EntitySystemEntryIndex(handle) / 512];
    CEntityIdentity* identity = chunk ? &chunk[EntitySystemEntryIndex(handle) % 512] : nullptr;
    if (!identity || identity->m_EHandle != handle.m_Index)
        return nullptr;
    return identity->m_pInstance;
}

inline CDAC_NPC* GetCasterUnit(const CDAC_Modifier* pModifier)
{
    if (!CasterEntityOfHandle(pModifier->m_hCaster))
        return nullptr;
    return ToDACNPC(CasterEntityOfHandle(pModifier->m_hCaster));
}
