// src: RTTI .?AVCCombatCharVisCache@@ (vtable client.dll:0xe67420 slot 24); public Source SDK 2013
//      game/server/basecombatcharacter.cpp CCombatCharVisCache::FrameUpdatePreEntityThink.
#include "../../include/source2/client_entities.h"
#include "../../include/source2/scene_precache_vis_systems.h"

extern "C" __declspec(dllimport) int RandomInt(int iMinVal, int iMaxVal); // src: imp:vstdlib.dll!RandomInt

#define VIS_CACHE_MIN_ENTRIES 256 // guess: name
#define VIS_CACHE_ENTRY_LIFE 10.0f // public SDK name

// client.dll:0x7a6030 (340 B)
void CCombatCharVisCache::v24() {
    // A few random entries a frame: those of removed entities and the ones that were not renewed for a while go
    if (m_VisCache.Count() < VIS_CACHE_MIN_ENTRIES)
        return;
    int nMaxElement = m_VisCache.MaxElement();
    for (int i = 0; i < 8; ++i) {
        int n = RandomInt(0, nMaxElement - 1);
        if (!m_VisCache.IsValidIndex(n))
            continue;
        const VisCacheEntry_t& entry = m_VisCache[n];
        if (!entry.m_hEntity1.IsValid() || !entry.m_hEntity2.IsValid() || ReadClientCurTime() - entry.m_flTime > VIS_CACHE_ENTRY_LIFE)
            m_VisCache.RemoveAt(n);
    }
}
