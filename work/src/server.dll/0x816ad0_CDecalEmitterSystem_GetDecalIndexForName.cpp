// src: RTTI .?AVCDecalEmitterSystem@@ slot 0; public Source SDK game/shared/decals.cpp
//      CDecalEmitterSystem::GetDecalIndexForName (server.dll:0x816ad0, twin client.dll:0x845380).
#include "../../include/source2/decal_emitter_system.h"
#include "../../include/source2/vstdlib_random.h"

// server.dll:0x816ad0 (360 B)
int CDecalEmitterSystem::GetDecalIndexForName(const char* decalname)
{
    if (!decalname || !decalname[0])
        return -1;

    int iDecal = m_Decals.Find(decalname);
    if (iDecal == m_Decals.InvalidIndex())
        return -1;

    const CUtlVector<int>& list = m_Decals.m_Elements[iDecal].indices;
    int count = list.Count();
    if (count <= 0)
        return -1;

    float totalweight = 0.0f;
    int slot = 0;

    for (int i = 0; i < count; i++) {
        int idx = list[i];
        DecalListEntry& item = m_AllDecals[idx];

        if (!totalweight)
            slot = idx;

        // Always assume very first slot will match
        totalweight += item.weight;
        if (!totalweight || random->RandomFloat(0, totalweight) < item.weight)
            slot = idx;
    }

    return m_AllDecals[slot].precache_index;
}
