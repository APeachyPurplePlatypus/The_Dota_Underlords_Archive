// src: public tier1 utlhashmap.h in the bit-vector form, bodies in the shared header; the maps are members of
//      CDACClientSimulation (client.dll:0x1159bd0). 0x675680 looks up m_nUnkc10 in the maps at +0xa88 and +0xae0 and reads a float.
#include "source2/dac_client_simulation.h"
#include "source2/tier1/utlhashmaplarge.h"

// client.dll:0x6a9730. guess: name and form; the element of the key, or null
float* FindElementPtr(CUtlHashMapLarge<int, float>& map, const int& nKey) {
    int iElement = map.Find(nKey);
    return iElement != map.InvalidIndex() ? &map[iElement] : nullptr;
}

// client.dll:0x6afaf0 (maps at +0x830 and +0x888)
template void CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::RehashNodesInBucket(int);

// client.dll:0x6b1350
template void CUtlHashMapLarge<int, float>::IncrementalRehash();
