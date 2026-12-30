#pragma once

#include "tier1/utlhashmaplarge.h"
#include "tier1/utlstring.h"

extern CUtlHashMapLarge<int, CUtlString> g_mapModifierNames; // src: guess - client.dll:0x115a8b8

// src: guess - client.dll:0x628a03 and 0x627490 use a pointer-sized mask for the
// current bucket, then check unmigrated buckets using the 32-bit rehash indices.
inline int FindModifierInBucket(ptrdiff_t bucket, int nID) {
    const auto& names = g_mapModifierNames;
    int node = names.m_vecHashBuckets.Base()[bucket].m_iNode;
    while (node != names.InvalidIndex()) {
        if (nID == names.Key(node))
            return node;
        node = names.m_memNodes[node].m_iNextNode;
    }
    return names.InvalidIndex();
}

inline int FindModifierNameIndex(int nID) {
    const auto& names = g_mapModifierNames;
    if (!names.Count())
        return names.InvalidIndex();

    int hash = int(names.m_HashFunc(nID));
    ptrdiff_t bucket = hash & (ptrdiff_t(names.m_vecHashBuckets.Count()) - 1);
    int node = FindModifierInBucket(bucket, nID);
    if (node != names.InvalidIndex())
        return node;

    for (int count = names.m_vecHashBuckets.Count() >> 1; count >= names.m_nMinRehashedBucket; count >>= 1) {
        int oldBucket = hash & (count - 1);
        if (names.m_bitsMigratedBuckets.Get(oldBucket))
            continue;
        node = names.FindInBucket(oldBucket, nID);
        if (node != names.InvalidIndex())
            return node;
    }
    return names.InvalidIndex();
}

inline const char* GetModifierName(int nID) {
    int node = FindModifierNameIndex(nID);
    return node == g_mapModifierNames.InvalidIndex() ? "<none>" : g_mapModifierNames.Element(node).Get();
}
