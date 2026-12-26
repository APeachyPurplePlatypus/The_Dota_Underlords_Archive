#pragma once
// src: public Source SDK basehandle.h CBaseHandle::Get, through the two entity list pointers of server.dll. A handle member is
//      read in place; the entity-system form of a handle (server_entity_iteration.h) is passed by value.
// Matched with it: server.dll:0x7c98b0 (both forms).
#include "source2/server_entity_iteration.h"

// The lookup takes two steps, identity first (public Source 2 SDK CHandle::Get): with one step the compiler keeps the identity in
// the register of the result (server.dll:0x7c3740, 0x7c35c0, 0x7ebfe0).
//
// WHICH LOOKUP A CALLER USES is read from its shipped instructions before compiling, never tried out:
//   `cmp r, -1` and `cmp r, -2` in front of a lookup -> EntityOfHandle; only `cmp r, -3; ja` -> the range lookups are the default.
// The rule is one-sided. The compiler folds two tests into one comparison unless the same handle is tested once more nearby:
// 336 of the 364 sites with two comparisons have a second test of the handle without a call in between, 586 of the 5,769 sites with
// one. 198 functions have a site with two, 190 of them also sites with one (server.dll, counted 2026-12-24).
// No single text fits all: 0x7d1d90 and 0x7bf590 match only with the range test, 0x9049a0 and 0x915690 only with two tests.
// guess: name. The identity a handle refers to in the given list; null when the slot was reused.
inline CEntityIdentity* HandleIdentity(const CConcreteEntityListView* pList, const CBaseHandle& hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int nEntry = HandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = pList->m_pChunks[nEntry / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nEntry % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index)
        return nullptr;
    return pIdentity;
}

inline CBaseEntity* EntityInstanceFromHandle(const CConcreteEntityListView* pList, const CBaseHandle& hEntity) {
    CEntityIdentity* pIdentity = HandleIdentity(pList, hEntity);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

// The two reserved handle values are tested apart, the chunk and the identity together.
// src: the lookup body of the matched server.dll:0x241bb0; also 0x9049a0, 0x915690. guess: name
inline CEntityIdentity* IdentityOfHandle(const CBaseHandle& handle) {
    if (!handle.IsValid() || handle.m_Index == 0xFFFFFFFEu)
        return nullptr;
    int entry = handle.IsValid() ? handle.GetEntryIndex() : CBaseHandle::ENT_ENTRY_MASK;
    CEntityIdentity* chunk = g_pEntityList->m_pChunks[entry / 512];
    CEntityIdentity* identity = chunk ? &chunk[entry % 512] : nullptr;
    if (!identity || identity->m_EHandle != handle.m_Index)
        return nullptr;
    return identity;
}

inline CBaseEntity* EntityOfHandle(const CBaseHandle& handle) {
    CEntityIdentity* identity = IdentityOfHandle(handle);
    return identity ? identity->m_pInstance : nullptr;
}

// An entity-system handle travels by value.
inline CBaseEntity* EntitySystemInstance(CBaseHandle hEntity) {
    return EntityInstanceFromHandle(reinterpret_cast<const CConcreteEntityListView*>(&g_pGameEntitySystem->m_EntityList), hEntity);
}

// src: public Source SDK basecombatcharacter.h
inline CBaseCombatWeapon* CBaseCombatCharacter::GetActiveWeapon() const {
    return static_cast<CBaseCombatWeapon*>(EntitySystemInstance(EntitySystemHandle(m_hActiveWeapon)));
}

// src: public Source SDK baseentity.h
inline CBaseEntity* CBaseEntity::GetOwnerEntity() const { return EntitySystemInstance(EntitySystemHandle(m_hOwnerEntity)); }
