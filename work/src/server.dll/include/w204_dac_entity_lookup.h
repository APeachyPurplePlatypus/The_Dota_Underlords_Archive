#pragma once
// Variant of include/w184_dac_entity_lookup.h (w204, 2026-11-28): identical except the validity test in
// EntityListInstance, written as two compares (`!IsValid() || == 0xFFFFFFFE`, w186 finding in
// work/notes/entity-handle-lookup-canonical-w174.md). A single lookup compiles to the same `cmp h,-3; ja` as
// the w184 form; where a second lookup of the same handle follows a failed first one, only this form gives the
// shipped `cmp h,-1; je; cmp h,-2; je` split. Same helper names as w174/w184: include one of them per TU.
// Base (w184) notes follow.
// src: RTTI .?AVCGameEntitySystem@@ (global server.dll:0x12538a0, cf. include/CSprite_think.h), RTTI .?AVCDACGameRules@@,
//      RTTI .?AVCDAC_NPC@@, schema CBaseEntity (m_bIsDACNPC +0x20b, m_hOwnerEntity +0x31c).
// Entity handle lookups as CDAC game code inlines them, through g_pEntityList (0x1298900, modifier handles) or
// g_pGameEntitySystem (0x12538a0, entity handles such as m_hOwnerEntity; the handle is first converted to
// entity-system form: entry index ENT_ENTRY_MASK when invalid, serial kept). Handles 0xfffffffe/0xffffffff
// are rejected, the entry index is taken CEntityHandle::GetEntryIndex-style, then the identity chunk table
// is indexed. CBaseHandle::Get() in tier1_containers.h compiles to a different instruction order.
// The identity chunk table sits at CGameEntitySystem+0x18 = m_EntityList+0x08 (~CConcreteEntityList
// server.dll:0xb2ac40 also walks it from +0x08). The shared entity_common.h CConcreteEntityList places its
// chunk arrays at +0x00, so the list is read through the shared CConcreteEntityListView (tier1_containers.h),
// which has the shipped layout (request logged in work/notes/FOR_AGY.md).
// The lookup chain is __forceinline: shipped code expands it at every call site, including functions with
// ten or more lookups (callers of FUN_1b4380 / FUN_725f60); plain inline leaves it out of line as soon as a
// translation unit has two callers.

#include "../../../include/source2/server_entities.h"
#include "../../../include/source2/dac_modifier.h"

inline const CConcreteEntityListView* GameEntityList()
{
    return reinterpret_cast<const CConcreteEntityListView*>(&g_pGameEntitySystem->m_EntityList);
}

// Entry index in entity-system form: ENT_ENTRY_MASK for an invalid handle (CEntityHandle::GetEntryIndex).
inline int EntitySystemEntryIndex(const CBaseHandle& h)
{
    if (!h.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

// Lookup of a handle in an entity list (512 CEntityIdentity per chunk); the identity must still carry the handle.
// noinline: forceinline, expanded at every call site in shipped code (server.dll 0x167970, 0x108190, 0x12a7b0; 0x2526b0 twice)
__forceinline CBaseEntity* EntityListInstance(const CConcreteEntityListView* pList, const CBaseHandle& hEnt)
{
    if (!hEnt.IsValid() || hEnt.m_Index == 0xFFFFFFFEu)
        return nullptr;
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index)
        return nullptr;
    return pIdentity->m_pInstance;
}

// Handle lookup through g_pEntityList (server.dll:0x1298900): modifier handles (CDAC_Modifier m_hParent, m_hCaster).
// noinline: forceinline, expanded at every call site in shipped code (server.dll 0x12a7b0, 0x144580 twice)
__forceinline CBaseEntity* EntityFromHandle(const CBaseHandle& h)
{
    return EntityListInstance(g_pEntityList, h);
}

// CGameEntitySystem lookup of an entity-system handle (taken by value).
// noinline: forceinline, expanded at every call site in shipped code (server.dll 0x167970, 0x108190; 0x2526b0 twice)
__forceinline CBaseEntity* GameEntityInstance(CBaseHandle hEnt)
{
    return EntityListInstance(GameEntityList(), hEnt);
}

// Handle lookup through g_pGameEntitySystem: networked handle -> entity-system handle (entry index, serial number).
// noinline: forceinline, expanded at every call site in shipped code (server.dll 0x167970, 0x108190; 0x2526b0 twice)
__forceinline CBaseEntity* GameEntityFromHandle(const CBaseHandle& h)
{
    return GameEntityInstance(CBaseHandle(EntitySystemEntryIndex(h) | ((int)h.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS)));
}

// CBaseEntity::m_bIsDACNPC marks CDAC_NPC instances (schema +0x20b).
// Written as two early returns: shipped code selects the pointer with cmovne where the result is used as a
// value (server.dll 0x357ca0, 0x167970) and branches straight to the failure path where the caller tests it
// (`if (pParent && pParent->IsAlive())`, server.dll 0x34f760, 0x142810); this one form gives both.
// noinline: forceinline, expanded at every call site in shipped code (server.dll 0x34f760 twice, 0x357ca0)
__forceinline CDAC_NPC* ToDACNPC(CBaseEntity* pEntity)
{
    if (pEntity == nullptr)
        return nullptr;
    if (pEntity->m_bIsDACNPC)
        return static_cast<CDAC_NPC*>(pEntity);
    return nullptr;
}

// Owner of an ability (CBaseEntity::m_hOwnerEntity) as a DAC unit.
// noinline: forceinline, expanded at every call site in shipped code (server.dll 0x167970, 0x108190; 0x2526b0 twice)
__forceinline CDAC_NPC* GetAbilityCaster(const CDAC_Ability* pAbility)
{
    return ToDACNPC(GameEntityFromHandle(pAbility->m_hOwnerEntity));
}

// CDAC_Modifier (dac_modifier.h) keeps its handles as uint32_t; they hold CHandle values.
// noinline: forceinline, expanded at every call site in shipped code (server.dll 0x12a7b0, 0x144580 twice)
__forceinline CDAC_NPC* GetModifierParent(const CDAC_Modifier* pModifier)
{
    return ToDACNPC(EntityFromHandle(reinterpret_cast<const CBaseHandle&>(pModifier->m_hParent)));
}

// noinline: forceinline, expanded at every call site in shipped code (server.dll 0x144580 twice)
__forceinline CDAC_NPC* GetModifierCaster(const CDAC_Modifier* pModifier)
{
    return ToDACNPC(EntityFromHandle(reinterpret_cast<const CBaseHandle&>(pModifier->m_hCaster)));
}

// Combat-event callers supply full game rules separately.
#ifndef DAC_ENTITY_LOOKUP_ONLY
// tier1 KeyValues readers used by modifier OnCreated (KeyValues in gameeventmanager.h has no GetFloat).
class KeyValues {
public:
    int GetInt(const char* pszKeyName, int nDefault);        // src: server.dll:0xbe0a50
    float GetFloat(const char* pszKeyName, float flDefault); // src: server.dll:0xbe0910
};

// ---- CDACGameRules (RTTI; the object in g_pGameRules, server.dll:0x12b5fc0) ----
class CDACGameRules : public CMultiplayRules {
public:
    // server.dll:0x1b4380 (491 B + chunks): builds and sends a sound-event message for pszSoundName on pUnit;
    // returns -1 when the rules have no sound context ([this+0x2f8] null). pOrigin (x,y,z) is optional.
    int FUN_1b4380(CDAC_NPC* pUnit, bool bFlag, const char* pszSoundName, const Vector* pOrigin, bool bFlag2);
};

inline CDACGameRules* DACGameRules()
{
    return static_cast<CDACGameRules*>(g_pGameRules);
}
#endif // DAC_ENTITY_LOOKUP_ONLY
