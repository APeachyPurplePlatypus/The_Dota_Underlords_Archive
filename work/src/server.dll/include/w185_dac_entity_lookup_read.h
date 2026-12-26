#pragma once
// Variant of the g_pEntityList lookup in include/w174_dac_entity_lookup.h (w185, 2026-11-28).
// src: RTTI .?AVCDAC_Modifier@@ / .?AVCDAC_Ability@@ (dynamic_cast targets), server.dll:0x1298900 (g_pEntityList).
// Same chain as w174's EntityListInstance, except that the handle value is read ONCE into a local and the identity's
// m_EHandle is compared with that local (SDK CBaseEntityList::LookupEntity style). In functions that look the same
// handle up twice with a call in between (server.dll 0x162450: two m_hAbility lookups around a dynamic_cast), the
// w174 form keeps the second handle in edx instead of the shipped r8d; this form gives the shipped allocation and
// still reproduces the w174/w189 single-lookup bodies (0x12a7b0, 0x11b300, 0x15d8b0, 0x2465d0 rebuilt with it).

#include "w174_dac_entity_lookup.h"

// noinline: forceinline, expanded at every call site in shipped code (server.dll 0x162450 twice)
__forceinline CBaseEntity* LookupEntity(const CBaseHandle& hEnt)
{
    uint32_t nHandle = hEnt.m_Index;
    if (nHandle > 0xFFFFFFFDu)
        return nullptr;
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != nHandle)
        return nullptr;
    return pIdentity->m_pInstance;
}

// CDAC_Modifier::m_hAbility (+0x5c) as CDAC_Ability (null-tested before the dynamic_cast, as shipped).
// noinline: forceinline, expanded at every call site in shipped code (server.dll 0x162450 twice)
__forceinline CDAC_Ability* LookupModifierAbility(const CDAC_Modifier* pModifier)
{
    CBaseEntity* pEntity = LookupEntity(reinterpret_cast<const CBaseHandle&>(pModifier->m_hAbility));
    if (!pEntity)
        return nullptr;
    return dynamic_cast<CDAC_Ability*>(pEntity);
}

// noinline: forceinline, same expansion as LookupModifierAbility (shipped expands every modifier handle lookup)
__forceinline CDAC_NPC* LookupModifierParent(const CDAC_Modifier* pModifier)
{
    return ToDACNPC(LookupEntity(reinterpret_cast<const CBaseHandle&>(pModifier->m_hParent)));
}

// noinline: forceinline, same expansion as LookupModifierAbility (shipped expands every modifier handle lookup)
__forceinline CDAC_NPC* LookupModifierCaster(const CDAC_Modifier* pModifier)
{
    return ToDACNPC(LookupEntity(reinterpret_cast<const CBaseHandle&>(pModifier->m_hCaster)));
}
