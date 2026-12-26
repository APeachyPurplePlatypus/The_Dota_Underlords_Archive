// src: public Source SDK game/server/basecombatcharacter.cpp CBaseCombatCharacter::FVisible and its visibility cache;
//      RTTI .?AVCBaseCombatCharacter@@ slot 188. The link step folds the one tree object into the tree functions.
#include <string.h>

#include "source2/entity_handle_parts.h"
#include "source2/server_entities.h"
#include "source2/server_entity_effects.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_world_leaves.h"
#include "source2/tier1/utlrbtree_insert.h"
#include "source2/tier1/utlvector.h"

struct VisibilityCacheEntry_t {
    CBaseEntity* pEntity1;
    CBaseEntity* pEntity2;
    CBaseHandle pBlocker;
    float time;
};

class CVisibilityCacheEntryLess {
public:
    CVisibilityCacheEntryLess(int) {}
    bool operator!() const { return false; }
    bool operator()(const VisibilityCacheEntry_t& lhs, const VisibilityCacheEntry_t& rhs) const {
        return memcmp(&lhs, &rhs, offsetof(VisibilityCacheEntry_t, pBlocker)) < 0;
    }
};

static CUtlRBTree<VisibilityCacheEntry_t, unsigned short, CVisibilityCacheEntryLess> g_VisibilityCache; // server.dll:0x11f8238
const float VIS_CACHE_ENTRY_LIFE = .090f;

extern ConVar ai_use_visibility_cache; // src: server.dll:0x127ecb0; guess: name (public Source SDK ShouldUseVisibilityCache)

enum { MASK_BLOCKLOS = 0x40 }; // the value the shipped code compares; guess: name (public Source SDK)

// server.dll:0x7b98f0 (830 B)
bool CBaseCombatCharacter::FVisible(CBaseEntity* pEntity, uint64_t traceMask, CBaseEntity** ppBlocker) {
    if (traceMask != MASK_BLOCKLOS || IsPlayer() || !ai_use_visibility_cache.GetInt() || pEntity == this)
        return FVisibleUncached(pEntity, traceMask, ppBlocker);

    VisibilityCacheEntry_t cacheEntry;

    if (this < pEntity) {
        cacheEntry.pEntity1 = this;
        cacheEntry.pEntity2 = pEntity;
    } else {
        cacheEntry.pEntity1 = pEntity;
        cacheEntry.pEntity2 = this;
    }

    int iCache = g_VisibilityCache.Find(cacheEntry);

    if (iCache != g_VisibilityCache.InvalidIndex()) {
        if ((!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) - g_VisibilityCache[iCache].time < VIS_CACHE_ENTRY_LIFE) {
            if (ppBlocker) {
                if (g_VisibilityCache[iCache].pBlocker.IsValid()) {
                    *ppBlocker = EntityInstanceFromHandle(g_pEntityList, g_VisibilityCache[iCache].pBlocker);
                    if (!*ppBlocker)
                        *ppBlocker = reinterpret_cast<CBaseEntity*>(ServerEntityWorldDetail::g_pWorldEntity);
                } else {
                    *ppBlocker = nullptr;
                }
            }
            return !g_VisibilityCache[iCache].pBlocker.IsValid();
        }
    } else {
        if (g_VisibilityCache.Count() != g_VisibilityCache.InvalidIndex())
            iCache = g_VisibilityCache.InsertAllowDuplicates(cacheEntry);
        else
            return FVisibleUncached(pEntity, traceMask, ppBlocker);
    }

    CBaseEntity* pBlocker = nullptr;
    if (ppBlocker == nullptr)
        ppBlocker = &pBlocker;

    bool bResult = FVisibleUncached(pEntity, traceMask, ppBlocker);

    if (!bResult)
        SetHandlePartsFromEntity(g_VisibilityCache[iCache].pBlocker, *ppBlocker);
    else
        g_VisibilityCache[iCache].pBlocker = CBaseHandle();

    g_VisibilityCache[iCache].time = (!gpGlobals ? 0.0f : gpGlobals->GetCurTime());

    return bResult;
}

// server.dll:0x7b9c40 (951 B)
void CBaseCombatCharacter::ResetVisibilityCache(CBaseCombatCharacter* pBCC) {
    if (!pBCC) {
        g_VisibilityCache.RemoveAll();
        return;
    }

    int i = g_VisibilityCache.FirstInorder();
    CUtlVector<unsigned short> removals;
    while (i != g_VisibilityCache.InvalidIndex()) {
        if (g_VisibilityCache[i].pEntity1 == pBCC || g_VisibilityCache[i].pEntity2 == pBCC)
            removals.AddToTail(i);
        i = g_VisibilityCache.NextInorder(i);
    }

    for (i = 0; i < removals.Count(); i++)
        g_VisibilityCache.RemoveAt(removals[i]);
}
