#pragma once
// Inline helpers that the ability cast bodies (CDAC_Ability::OnSpellStart overrides, vtable slot 245) expand at their
// call sites. Owner: worker ab1 (2026-11-29). Class A (new file, inline helpers only).
// src: str "CDAC_Item_BloodthornOld::OnSpellStart" (server.dll:0xd4b070, the KeyValues name in the slot-245 override
//      0x24ca30): the slot's name is OnSpellStart.
#include "server_entities.h"
#include "server_dac_gamerules_w20.h"
#include "dac_modifier.h"
#include "server_dac_underlord_thinker.h"

// Per-level special value of an ability: the list loaded by LoadKV3FloatVector / LoadKV3IntVector in Spawn, indexed
// by m_iLevel - 1 clamped to the last entry; an empty list reads as zero, a negative index reads the first entry.
// guess: name (the same lookup is CDAC_AbilityLevelArray<T>::GetForLevel in server_abilities.h and
//        GetSynergyLevelValue in work/src/server.dll/include/dac_modifier_events.h; this form takes the real
//        CUtlVector member). Shipped shape: `lea r8d,[level-1]; test count; lea eax,[count-1]; cmp; cmovge` at
//        server.dll 0x26ec16, 0x12a62b, 0x172a1d.
inline float GetLevelSpecialValue(const CUtlVector<float>& vecValues, int32_t nLevel)
{
    int32_t nIndex = nLevel - 1;
    if (vecValues.Count() == 0)
        return 0.0f;
    nIndex = (nIndex < vecValues.Count() - 1) ? nIndex : (vecValues.Count() - 1);
    if (nIndex < 0)
        return vecValues[0];
    return vecValues[nIndex];
}

inline int32_t GetLevelSpecialValue(const CUtlVector<int32_t>& vecValues, int32_t nLevel)
{
    int32_t nIndex = nLevel - 1;
    if (vecValues.Count() == 0)
        return 0;
    nIndex = (nIndex < vecValues.Count() - 1) ? nIndex : (vecValues.Count() - 1);
    if (nIndex < 0)
        return vecValues[0];
    return vecValues[nIndex];
}

// The entity an ability is parented to (its unit), through the scene-node hierarchy; null without a parent.
// guess: name. Conditional-expression form: shipped code copies the typed null (`mov rsi,rdi`, server.dll 0x26ec81);
//        the early-return form of GetAbilityParentUnit (work/src/server.dll/0x13b5b0_*.cpp) gives `mov esi,edi`.
inline CBaseEntity* GetAbilityParentEntity(const CDAC_Ability* pAbility)
{
    CGameSceneNode* pParentNode = pAbility->m_pGameSceneNode->m_pParent;
    return pParentNode ? static_cast<CBaseEntity*>(pParentNode->m_pOwner) : nullptr;
}

// server.dll:0x2b3390 (597 B): fires MODIFIER_PROPERTY_REFLECT_SPELL (114) on the unit's modifiers with pAbility in
// the params; true when a modifier answered it (the cast bodies return without effect then).
// guess: name (Dota API TriggerSpellReflect); declared as a free function because its class is not evidenced
//        (first argument is the target unit, read at +0x440 = its modifier manager).
bool DAC_TriggerSpellReflect(CDAC_NPC* pTarget, CDAC_Ability* pAbility);

// The game rules object as its DAC class (g_pGameRules, server.dll:0x12b5fc0; RTTI .?AVCDACGameRules@@).
// guess: name (same helper as the private one in work/src/server.dll/include/w184_dac_entity_lookup.h).
inline CDACGameRules* DACGameRules()
{
    return static_cast<CDACGameRules*>(g_pGameRules);
}

// ---- Purge (worker ab2, 2026-11-29; class A addition) ----
// src: mac552 server 0x3573b0 (out of line there, called by the cast bodies as `(pTarget, this, flags)`; expanded at
//      the call sites on Windows: server.dll 0x11ad3c..0x11adc2 with flags 2) and mac552 0x55e940 (the indexed
//      modifier getter it calls with `false`). Flag bits read by the mac body: 2, 4, 8, 0x10, 0x20.
// guess: every name here (Dota CDOTA_BaseNPC::Purge(bRemovePositiveBuffs, bRemoveDebuffs, bFrameOnly, bRemoveStuns,
//        bRemoveExceptions) has the same tests). Free functions because CDAC_NPC / CDAC_ModifierManager are declared
//        in headers of other owners; they are members there (first argument = this on mac).
enum DACPurgeFlags_t {
    DAC_PURGE_BUFFS = 2,            // modifiers whose IsDebuff() is false
    DAC_PURGE_DEBUFFS = 4,          // modifiers whose IsDebuff() is true
    DAC_PURGE_STUNS = 8,            // also IsStunDebuff() modifiers
    DAC_PURGE_STRONG = 0x10,        // also modifiers that only answer slot 11
    DAC_PURGE_THIS_FRAME_ONLY = 0x20, // only modifiers created in the current frame
};

// server.dll:0x2a2d00: ends a modifier. mac552 0x552dd0 receives (modifier, true, source caster or null, source
// ability); the Windows callee reads only the first two (its callers set rcx / dl), so it is declared with two.
// Same declaration as work/src/server.dll/include/w189_dac_modifier_decls.h.
void FUN_2a2d00(CDAC_Modifier* pModifier, bool bFlag);

inline CDAC_Modifier* DAC_GetModifier(CDAC_ModifierManager* pManager, int nIndex, bool bIncludeMarkedForDeletion)
{
    if (!pManager->m_modifierlist.IsValidIndex(nIndex))
        return nullptr;
    CDAC_Modifier* pModifier = static_cast<CDAC_Modifier*>(pManager->m_modifierlist[nIndex]);
    if (pModifier && pModifier->m_bMarkedForDeletion && !bIncludeMarkedForDeletion)
        return nullptr;
    return pModifier;
}

// Removes the unit's modifiers selected by nFlags, last to first; returns how many were removed.
inline int DAC_Purge(CDAC_NPC* pUnit, CDAC_Ability* pSourceAbility, int nFlags)
{
    int nPurged = 0;
    for (int i = pUnit->m_pModifierManager->m_modifierlist.Count() - 1; i >= 0; --i) {
        CDAC_Modifier* pModifier = DAC_GetModifier(pUnit->m_pModifierManager, i, false);
        if (!pModifier)
            continue;
        if (pModifier->m_bMarkedForDeletion)
            continue;
        if (pModifier->IsPermanent())
            continue;
        if (nFlags & DAC_PURGE_STRONG) {
            if (!pModifier->DestroyOnExpire() && !pModifier->Unk_11())
                continue;
        } else if (!pModifier->DestroyOnExpire()) {
            continue;
        }
        if (!pModifier->IsDebuff() && !(nFlags & DAC_PURGE_BUFFS))
            continue;
        if (pModifier->IsDebuff() && !(nFlags & DAC_PURGE_DEBUFFS))
            continue;
        if ((nFlags & DAC_PURGE_THIS_FRAME_ONLY) && pModifier->m_iCreationFrame != gpGlobals->m_nFrameCount)
            continue;
        if (pModifier->IsStunDebuff() && !(nFlags & DAC_PURGE_STUNS))
            continue;
        FUN_2a2d00(pModifier, true);
        ++nPurged;
    }
    return nPurged;
}

// ---- Projectile-hit record (worker ab2, 2026-11-29; class A addition: the type was only forward-declared) ----
// The argument of CDAC_Ability::OnProjectileHit / OnProjectileThink (slots 255 / 256), built on the stack by
// CDAC_ProjectileManager (server.dll 0x2efdd0, 0x2f0a30) and CDAC_Modifier_Luna_MoonGlaive (0xfd1d0); 0x20 bytes.
// src: work/notes/dac-vtable-and-type-map.md section 2.3 (layout from the producers); +0x04 is looked up as an
//      entity handle through g_pEntityList by the callbacks (server.dll 0xdc9d5).
// guess: type and member names (no RTTI, schema or string names it; Dota OnProjectileHit(hTarget, vLocation) roles).
struct DACProjectileHitInfo_t {
    int32_t m_nProjectileID;        // +0x00
    CHandle<CBaseEntity> m_hTarget; // +0x04
    bool m_bFlag;                   // +0x08 guess: 0 at both manager producers; Luna_MoonGlaive passes a flag
    Vector m_vLocation;             // +0x0c
    void* m_pExtraData;             // +0x18 guess: the projectile's +0x48 pointer
};
static_assert(sizeof(DACProjectileHitInfo_t) == 0x20, "DACProjectileHitInfo_t size");
static_assert(offsetof(DACProjectileHitInfo_t, m_vLocation) == 0x0c, "DACProjectileHitInfo_t::m_vLocation");
