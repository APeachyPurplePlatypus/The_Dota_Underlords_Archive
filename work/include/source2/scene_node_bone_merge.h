#pragma once
// The bones a scene node shares with its parent; CGameSceneNode::m_pAlignedData points to this block.
// src: written by client.dll:0x7179c0 (str "CGameSceneNode::BuildBoneMergeWork"), read by server.dll:0x789d10. guess: struct and member names
#include <stddef.h>
#include <stdint.h>

#include "source2/game_vector_element_types.h"

struct alignas(16) BoneMergeEntry_t {
    int32_t m_nParentBone;       // +0x00 number in the skeleton of the parent (client.dll:0xaeb8cf)
    int32_t m_nBone;             // +0x04 number in the skeleton of the node (client.dll:0xaeb8e0)
    matrix3x4a_t m_BoneToParent; // +0x10
};
static_assert(sizeof(BoneMergeEntry_t) == 0x40, "BoneMergeEntry_t size");

struct BoneMergeData_t {
    matrix3x4a_t m_BoneToRoot;     // +0x00 after the schema member m_bDirtyBoneMergeBoneToRoot
    int32_t m_nCount;              // +0x30
    BoneMergeEntry_t m_Entries[1]; // +0x40, m_nCount of them
};
static_assert(offsetof(BoneMergeData_t, m_nCount) == 0x30, "BoneMergeData_t::m_nCount");
static_assert(offsetof(BoneMergeData_t, m_Entries) == 0x40, "BoneMergeData_t::m_Entries");
