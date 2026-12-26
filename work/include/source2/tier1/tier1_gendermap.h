#pragma once
// src: str (`host.dll` .rdata:0x33dc70: "CUtlRBTree<struct CUtlMap<char const *,enum gender_t,unsigned char,...>");
//      host.dll:0x1e77a0 (Purge, 196B), 0x1e7ae0 (InsertRebalance, 628B 3ch),
//      0x1e7d60 (RotateLeft, 360B 5ch exact-refs), 0x1e7ed0 (RotateRight, 361B 5ch exact-refs).
// Reuses read-only tier1/utlorderedmap.h (zero frozen-header edits).

#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_NEW
#endif
#include "utlorderedmap.h"

enum gender_t : int32_t {
    GENDER_NONE = 0,
    GENDER_MALE = 1,
    GENDER_FEMALE = 2
};

struct ActorGenderMapNode_t {
    const char* key;
    gender_t elem;
};
static_assert(sizeof(UtlRBTreeNode_t<ActorGenderMapNode_t, uint8_t>) == 24, "ActorGenderMapNode_t RB-tree node size");
