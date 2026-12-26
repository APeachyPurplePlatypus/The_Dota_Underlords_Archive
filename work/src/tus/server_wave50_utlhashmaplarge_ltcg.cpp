// src: public Source SDK public/tier1/utlhashmaplarge.h & public/tier1/bitvec.h
//      CUtlHashMapLarge<uint32_t, int32_t>::RemoveAt (server.dll:0x374070, client.dll:0x2480d0, 499 B x 2 = 998 B),
//      CUtlHashMapLarge<uint32_t, uint64_t>::RemoveAt (server.dll:0x1f4ba0, client.dll:0x6ac4c0, 499 B x 2 = 998 B),
//      CUtlHashMapLarge<uint32_t, HashMapElem32>::RehashNodesInBucket (server.dll:0x3795f0, client.dll:0x6d6fb0, 272 B x 2 = 544 B),
//      CVarBitVecBase<int>::Resize (host.dll:0x1db910, 443 B).
// Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include /GL (LTCG via link_ltcg.py).
// Reads frozen source2/tier1/utlhashmaplarge.h 100% read-only.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlhashmaplarge.h"

struct HashMapElem32 {
    uint64_t m_Words[4];
};
static_assert(sizeof(HashMapElem32) == 32, "HashMapElem32 size");

template <typename K, typename V>
static int ExerciseHashMapLarge(CUtlHashMapLarge<K, V>* pMap, int nOp, const K& key, const V& val, int iNode) {
    if (nOp == 0) {
        return pMap->Insert(key, val);
    }
    if (nOp == 1) {
        return pMap->Find(key);
    }
    if (nOp == 2) {
        pMap->RemoveAt(iNode);
        return 0;
    }
    if (nOp == 3) {
        pMap->EnsureCapacity(iNode);
        return 0;
    }
    if (nOp == 4) {
        pMap->RemoveAll();
        return 0;
    }
    return pMap->FindOrInsert(key, val);
}

extern "C" int __cdecl DriveHashMapLargeLtcg(int nWhich, void* pMap, int nOp, uint32_t key, const void* pVal, int iNode) {
    switch (nWhich) {
    case 0:
        return ExerciseHashMapLarge(
            static_cast<CUtlHashMapLarge<uint32_t, int32_t>*>(pMap),
            nOp, key, *static_cast<const int32_t*>(pVal), iNode);
    case 1:
        return ExerciseHashMapLarge(
            static_cast<CUtlHashMapLarge<uint32_t, uint64_t>*>(pMap),
            nOp, key, *static_cast<const uint64_t*>(pVal), iNode);
    case 2:
        return ExerciseHashMapLarge(
            static_cast<CUtlHashMapLarge<uint32_t, HashMapElem32>*>(pMap),
            nOp, key, *static_cast<const HashMapElem32*>(pVal), iNode);
    default:
        return -1;
    }
}
