// src: str "C:\buildworker\dac_rel_win64\build\src\game\shared\skeletoninstance.cpp" (line 0xdf5);
//      server.dll:0x789c90 (585 B, 5ch) and client.dll:0x76d200 (585 B, 5ch);
//      CModelState::UpdateBoneFlagsForHierarchy declared in source2/client_entities.h.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include <atomic>
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/tier0_fastmutex.h"

static const char* const kSkeletonInstanceCpp = "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\skeletoninstance.cpp";

// src: disasm server.dll:0x789dc0..0x789de8 & 0x789e56..0x789e7e (0x40-byte bone-merge entry at m_pAlignedData+0x40)
struct BoneMergeEntry_t {
    int32_t m_nChildBone;        // +0x00
    int32_t m_nParentBone;       // +0x04
    uint8_t m_OpaqueEntry[0x38]; // +0x08..+0x40 // RULE-EXCEPTION: filler-member, unread bone-merge transform span in UpdateBoneFlagsForHierarchy
};
static_assert(sizeof(BoneMergeEntry_t) == 0x40, "BoneMergeEntry_t size");

// src: disasm server.dll:0x789da4..0x789db6 (m_pAlignedData header: count at +0x30, entries at +0x40)
struct BoneMergeData_t {
    uint8_t m_OpaqueHead[0x30];    // +0x00..+0x30 // RULE-EXCEPTION: filler-member, unread bone-merge header span
    int32_t m_nCount;              // +0x30
    uint8_t m_OpaqueMid[0x0c];     // +0x34..+0x40 // RULE-EXCEPTION: filler-member, unread span between m_nCount and m_Entries
    BoneMergeEntry_t m_Entries[1]; // +0x40
};
static_assert(offsetof(BoneMergeData_t, m_nCount) == 0x30, "BoneMergeData_t::m_nCount");
static_assert(offsetof(BoneMergeData_t, m_Entries) == 0x40, "BoneMergeData_t::m_Entries");

extern void ModelState_ApplyModelBoneFlags(CModelState* pState, const void* pModel); // src: server.dll:0x789ee0, client.dll:0x76d450

static inline CSkeletonInstance* GetOuterSkeleton(CModelState* pState) {
    return reinterpret_cast<CSkeletonInstance*>(reinterpret_cast<char*>(pState) - offsetof(CSkeletonInstance, m_modelState));
}

static inline uint32_t* GetModelBoneFlags(CModelState* pState) {
    return *reinterpret_cast<uint32_t**>(&pState->m_OpaqueClothTail[0]);
}

static inline BoneMergeData_t* GetNodeBoneMerge(CGameSceneNode* pNode) {
    return static_cast<BoneMergeData_t*>(pNode->m_pAlignedData);
}

bool CModelState::UpdateBoneFlagsForHierarchy() {
    std::atomic_thread_fence(std::memory_order_acquire);
    if (!m_OpaqueModelTail[0]) {
        return true;
    }
    CSkeletonInstance* pOuter = GetOuterSkeleton(this);
    CAutoLockT<CThreadFastMutex> lock(*reinterpret_cast<CThreadFastMutex*>(pOuter->m_WorldSpaceMutex), kSkeletonInstanceCpp, 0xdf5);
    bool bCleared = true;
    if (m_OpaqueModelTail[0]) {
        const void* const* hModel = reinterpret_cast<const void* const*>(m_hModel);
        const void* pModel = hModel ? *hModel : nullptr;
        for (int i = 0; i < m_nModelBoneCount; ++i) {
            GetModelBoneFlags(this)[i] &= ~0xC0000u;
        }
        if ((pOuter->m_bForceParentToBeNetworked[1] & 1) ||
            (pOuter->m_nHierarchyType == 1 && (!GetNodeBoneMerge(pOuter) || !GetNodeBoneMerge(pOuter)->m_Entries))) {
            bCleared = false;
        }
        if (m_nModelBoneCount != 0) {
            if (GetNodeBoneMerge(pOuter) && pOuter->m_nHierarchyType == 1) {
                BoneMergeEntry_t* pEntries = GetNodeBoneMerge(pOuter)->m_Entries;
                if (pEntries) {
                    int nCount = GetNodeBoneMerge(pOuter)->m_nCount;
                    for (int i = 0; i < nCount; ++i) {
                        int nParentBone = pEntries[i].m_nParentBone;
                        if (nParentBone >= 0 && nParentBone < m_nModelBoneCount) {
                            GetModelBoneFlags(this)[nParentBone] |= 0x80000u;
                        }
                    }
                }
            }
            for (CGameSceneNode* pChild = static_cast<CGameSceneNode*>(pOuter->m_pChild); pChild; pChild = pChild->m_pNextSibling) {
                CSkeletonInstance* pChildSkel = static_cast<CSkeletonInstance*>(pChild->GetSkeletonForAnim());
                BoneMergeEntry_t* pEntries = (GetNodeBoneMerge(pChild) && pChild->m_nHierarchyType == 1) ? GetNodeBoneMerge(pChild)->m_Entries : nullptr;
                if (pChildSkel && (pChildSkel->m_bForceParentToBeNetworked[1] & 3)) {
                    bCleared = false;
                } else {
                    int nCount = (pEntries && GetNodeBoneMerge(pChild) && pChild->m_nHierarchyType == 1) ? GetNodeBoneMerge(pChild)->m_nCount : 0;
                    for (int i = 0; i < nCount; ++i) {
                        int nChildBone = pEntries[i].m_nChildBone;
                        if (nChildBone >= 0 && nChildBone < m_nModelBoneCount) {
                            GetModelBoneFlags(this)[nChildBone] |= 0x40000u;
                        }
                    }
                }
            }
        }
        ModelState_ApplyModelBoneFlags(this, pModel);
        if (bCleared) {
            m_OpaqueModelTail[0] = 0;
        }
    }
    return bCleared;
}
