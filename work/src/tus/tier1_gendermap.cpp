// src: str (`host.dll` .rdata:0x33dc70: "CUtlRBTree<struct CUtlMap<char const *,enum gender_t,unsigned char,...>");
//      host.dll:0x1e77a0 (Purge, 196B), 0x1e7ae0 (InsertRebalance, 628B 3ch),
//      0x1e7d60 (RotateLeft, 360B 5ch exact-refs), 0x1e7ed0 (RotateRight, 361B 5ch exact-refs).
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).

#define UTLORDEREDMAP_DEFINE_OUT_OF_LINE
#include "source2/tier1/tier1_gendermap.h"

template void CUtlOrderedSet<ActorGenderMapNode_t, uint8_t>::Purge();
template void CUtlRBTree<
    ActorGenderMapNode_t,
    uint8_t,
    bool (*)(const ActorGenderMapNode_t&, const ActorGenderMapNode_t&),
    CUtlDirectMemory<UtlRBTreeNode_t<ActorGenderMapNode_t, uint8_t>, uint8_t>>::InsertRebalance(uint8_t);
template void CUtlRBTree<
    ActorGenderMapNode_t,
    uint8_t,
    bool (*)(const ActorGenderMapNode_t&, const ActorGenderMapNode_t&),
    CUtlDirectMemory<UtlRBTreeNode_t<ActorGenderMapNode_t, uint8_t>, uint8_t>>::RotateLeft(uint8_t);
template void CUtlRBTree<
    ActorGenderMapNode_t,
    uint8_t,
    bool (*)(const ActorGenderMapNode_t&, const ActorGenderMapNode_t&),
    CUtlDirectMemory<UtlRBTreeNode_t<ActorGenderMapNode_t, uint8_t>, uint8_t>>::RotateRight(uint8_t);
