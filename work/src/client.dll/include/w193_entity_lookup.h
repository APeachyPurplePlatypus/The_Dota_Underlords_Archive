#pragma once
// src: RTTI .?AVCGameEntitySystem@@ (client.dll:0x111b040 is the CGameEntitySystem allocated with 0x20c0 bytes and
//      constructed at client.dll:0x7074c6..0x707511, str "client_entities"), RTTI .?AVC_BaseEntity@@,
//      schema C_BaseEntity (m_hOwnerEntity +0x3a8, m_bIsDACNPC +0x4c8).
// Client form of the inline entity-handle lookup (the server form is work/src/server.dll/include/w174_dac_entity_lookup.h,
// see work/notes/entity-handle-lookup-canonical-w174.md, section "client form"). client.dll has the same two forms:
//   (a) g_pEntityList (client.dll:0x1131258, identity chunks at +0x08), raw handle taken by const CBaseHandle&;
//   (b) g_pGameEntitySystem (client.dll:0x111b040, chunks at CGameEntitySystem+0x18 = m_EntityList+0x08), the handle first
//       converted to entity-system form (entry index ENT_ENTRY_MASK when invalid, serial kept) and passed BY VALUE.
// The instance is a C_BaseEntity: the shared CEntityIdentity (tier1_containers.h) types m_pInstance as the server
// CBaseEntity, which the client never defines, so the instance pointer is reinterpreted. The lookup is written as
// identity first, then instance (see EntityListInstance); that split also reproduces the server proofs.
// The chain is __forceinline for the same reason as on the server: shipped code expands it at every call site.

#include "../../../include/source2/client_entities.h"
#include "../../../include/source2/gameentitysystem.h"

extern CGameEntitySystem* g_pGameEntitySystem; // src: client.dll:0x111b040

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

// Identity of a handle in an entity list (512 CEntityIdentity per chunk); the identity must still carry the handle.
// noinline: forceinline, expanded at every call site in shipped code (client.dll 0x86eb90, 0x083090, 0x7ef0c0)
__forceinline CEntityIdentity* EntityListIdentity(const CConcreteEntityListView* pList, const CBaseHandle& hEnt)
{
    // Two tests, one for each reserved value. The compiler folds them into one range test (> 0xFFFFFFFD); behind a test for -1 in the
    // caller only the comparison with -2 is left, which shows them as separate (client.dll:0x1e2990 in 0x1e28f0, 0x1a3eb9 in 0x1a3e80).
    // guess: the meaning of -2 (a second reserved handle value; nothing seen so far stores it).
    if (hEnt.m_Index == 0xFFFFFFFFu || hEnt.m_Index == 0xFFFFFFFEu)
        return nullptr;
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index)
        return nullptr;
    return pIdentity;
}

// Entity of a handle: the identity's instance. The identity-then-instance split decides the register choice when the
// result goes straight into a call argument (client.dll 0x083090: identity in rax, `mov rcx,[rax]`); folding the
// instance read into the lookup gives `mov rcx,[rcx]` there and only matches the simpler call sites.
// noinline: forceinline, expanded at every call site in shipped code (client.dll 0x86eb90, 0x083090, 0x7ef0c0)
__forceinline C_BaseEntity* EntityListInstance(const CConcreteEntityListView* pList, const CBaseHandle& hEnt)
{
    CEntityIdentity* pIdentity = EntityListIdentity(pList, hEnt);
    return pIdentity ? reinterpret_cast<C_BaseEntity*>(pIdentity->m_pInstance) : nullptr;
}

// Form (a): handle lookup through g_pEntityList (client.dll:0x1131258).
// noinline: forceinline, expanded at every call site in shipped code (client.dll 0x86eb90, 0x083090)
__forceinline C_BaseEntity* EntityFromHandle(const CBaseHandle& h)
{
    return EntityListInstance(g_pEntityList, h);
}

// Form (b): CGameEntitySystem lookup of an entity-system handle (taken by value).
// noinline: forceinline, expanded at every call site in shipped code (client.dll 0x7ef0c0, 0x886c70)
__forceinline C_BaseEntity* GameEntityInstance(CBaseHandle hEnt)
{
    return EntityListInstance(GameEntityList(), hEnt);
}

// Form (b): networked handle -> entity-system handle (entry index, serial number), then the CGameEntitySystem lookup.
// noinline: forceinline, expanded at every call site in shipped code (client.dll 0x7ef0c0, 0x886c70)
__forceinline C_BaseEntity* GameEntityFromHandle(const CBaseHandle& h)
{
    return GameEntityInstance(CBaseHandle(EntitySystemEntryIndex(h) | ((int)h.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS)));
}

// Source c_baseplayer.h helper: the entity as a player, or null (null-safe, C_BaseEntity::IsPlayer slot 148).
inline C_BasePlayer* ToBasePlayer(C_BaseEntity* pEntity)
{
    if (!pEntity || !pEntity->IsPlayer())
        return nullptr;
    return static_cast<C_BasePlayer*>(pEntity);
}
