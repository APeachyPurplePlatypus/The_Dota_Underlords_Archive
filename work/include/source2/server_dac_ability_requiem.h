#pragma once
// src: RTTI CDAC_Ability_ShadowFiend_Requiem; ability keys radius, line_width_start,
// line_width_end, speed, damage in its Spawn; slot 255 server.dll:0x0f89b0.
#include "server_dac_ability_cast.h"
#include "server_dac_modifier_jull_happyhour.h"

// Partial declaration: only the evidenced ability-special prefix is modeled here.
class CDAC_Ability_ShadowFiend_Requiem : public CDAC_Ability {
public:
    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override;
    CUtlVector<int32_t> m_vecRadius;
    CUtlVector<int32_t> m_vecLineWidthStart;
    CUtlVector<int32_t> m_vecLineWidthEnd;
    CUtlVector<int32_t> m_vecSpeed;
    CUtlVector<int32_t> m_vecDamage;
};
static_assert(offsetof(CDAC_Ability_ShadowFiend_Requiem, m_vecDamage) == 0x598, "damage offset");

namespace DACRequiemDetail {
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
    if (hEnt.m_Index > 0xFFFFFFFDu)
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


}
