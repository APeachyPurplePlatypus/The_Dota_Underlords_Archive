// client.dll 0xaeb780, server.dll 0xb9cda0 (416 B each). The bones that two model skeletons share by name.
// src: guess - names, after its only caller CGameSceneNode::BuildBoneMergeWork (client.dll:0x7179c0)
#include "source2/client_entities.h"
#include "source2/interfaces/istringtokensystem.h"
#include "source2/model_skeleton.h"
#include "source2/scene_node_bone_merge.h"
#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utlstring.h"

inline bool operator==(const CUtlStringToken& a, const CUtlStringToken& b) { return a.m_nHashCode == b.m_nHashCode; }
void SetIdentityMatrix(matrix3x4_t& matrix); // src: client.dll:0xadc700, public SDK name

static const int INVALID_BONE = -1;

static inline int FindBone(const ModelSkeletonData_t* pSkeleton, CUtlStringToken name) {
    int nEntry = pSkeleton->m_BoneByName.LookupKey(name, name.m_nHashCode);
    if (!pSkeleton->m_BoneByName.IsValidHandle(nEntry))
        return INVALID_BONE;
    return pSkeleton->m_BoneByName.m_table[nEntry].m_KV.m_Data;
}

int FindSharedBones(const ModelSkeletonData_t* pParentSkeleton, const ModelSkeletonData_t* pSkeleton, BoneMergeEntry_t* pEntries, int nMaxEntries) {
    int nShared = 0;
    int nBoneCount = pSkeleton->GetNumBones();
    for (int nBone = 0; nBone < nBoneCount; ++nBone) {
        int nParentBone = FindBone(pParentSkeleton, StringTokenOrZero(pSkeleton->GetBoneName(nBone)));
        if (nParentBone == INVALID_BONE)
            continue;

        if (nShared < nMaxEntries) {
            pEntries[nShared].m_nParentBone = nParentBone;
            pEntries[nShared].m_nBone = nBone;
            SetIdentityMatrix(pEntries[nShared].m_BoneToParent);
        }
        ++nShared;
    }
    return nShared;
}
