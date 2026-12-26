// src: RTTI .?AVCDecalEmitterSystem@@ slot 0; public Source SDK game/shared/decals.cpp
//      CDecalEmitterSystem::GetDecalIndexForName (client.dll:0x845380, twin server.dll:0x816ad0).
#include "../../include/source2/decal_emitter_system.h"
#include "../../include/source2/vstdlib_random.h"

// The client's uniform random stream is an object here, called through its vtable. // guess: names
class CUniformRandomStream;
extern CUniformRandomStream g_ClientRandomStream; // src: client.dll:0x1169b00
inline IUniformRandomStream* RandomStream() { return reinterpret_cast<IUniformRandomStream*>(&g_ClientRandomStream); }

// client.dll:0x845380 (364 B)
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
        if (!totalweight || RandomStream()->RandomFloat(0, totalweight) < item.weight)
            slot = idx;
    }

    return m_AllDecals[slot].precache_index;
}
