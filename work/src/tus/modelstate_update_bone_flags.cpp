// src: str "C:\buildworker\dac_rel_win64\build\src\game\shared\skeletoninstance.cpp" (line 0xdf5);
//      server.dll:0x789c90 (585 B, 5ch) and client.dll:0x76d200 (585 B, 5ch);
//      CModelState::UpdateBoneFlagsForHierarchy declared in source2/client_entities.h.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /volatileMetadata-`).

#include <atomic>
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/scene_node_bone_merge.h"
#include "source2/tier0_fastmutex.h"

static const char* const kSkeletonInstanceCpp = "C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\skeletoninstance.cpp";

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
                        int nBone = pEntries[i].m_nBone;
                        if (nBone >= 0 && nBone < m_nModelBoneCount) {
                            GetModelBoneFlags(this)[nBone] |= 0x80000u;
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
                        int nParentBone = pEntries[i].m_nParentBone;
                        if (nParentBone >= 0 && nParentBone < m_nModelBoneCount) {
                            GetModelBoneFlags(this)[nParentBone] |= 0x40000u;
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
