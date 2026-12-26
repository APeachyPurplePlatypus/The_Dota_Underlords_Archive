// src: RTTI .?AVCSkeletonInstance@@ (client.dll); schema enum HierarchyType_t (str "HIERARCHY_BONE_MERGE")
#include "../../include/source2/client_entities.h"
#include "../../include/source2/tier1_containers.h"

// The questions about names the model answers. guess: class names
struct CModelSkeletonData {
    int FindBone(CUtlStringToken nName) const; // src: client.dll:0xaebe70, -1 without one
};
struct CModelNames {
    uint8_t LookupAttachment(CUtlStringToken nName) const; // src: client.dll:0xaec5c0, 0 without one
    const CModelSkeletonData* GetSkeleton() const;         // src: client.dll:0xaee480
};

static inline const CModelNames* GetModel(const CSkeletonInstance* pSkeleton) {
    void* hModel = pSkeleton->m_modelState.m_hModel;
    return hModel ? *static_cast<const CModelNames**>(hModel) : nullptr;
}
static inline uint8_t LookupAttachmentToken(CSkeletonInstance* pSkeleton, CUtlStringToken nName) {
    uint8_t nAttachment;
    if (pSkeleton->m_pAttachmentOverride && pSkeleton->m_pAttachmentOverride->LookupAttachmentOverride(nName, &nAttachment) == 0)
        return nAttachment;
    void* hModel = pSkeleton->m_modelState.m_hModel;
    return hModel ? (*static_cast<const CModelNames**>(hModel))->LookupAttachment(nName) : 0;
}

// src: schema enum HierarchyType_t
enum HierarchyType_t { HIERARCHY_NONE, HIERARCHY_BONE_MERGE, HIERARCHY_ATTACHMENT, HIERARCHY_ABSORIGIN, HIERARCHY_BONE };
// The tokens of the two special attachment names
enum : uint32_t { TOKEN_ABSORIGIN = 0xe4e97b22 /* "!absorigin" */, TOKEN_BONEMERGE = 0x1c9748e6 /* "!bonemerge" */ };

// client.dll:0x771390 (207 B): what the name of an attachment stands for in this model
int CSkeletonInstance::GetHierarchyType(CUtlStringToken nAttachName) {
    if (nAttachName.m_nHashCode == 0 || nAttachName.m_nHashCode == TOKEN_ABSORIGIN || !m_modelState.m_hModel)
        return HIERARCHY_ABSORIGIN;
    if (nAttachName.m_nHashCode == TOKEN_BONEMERGE)
        return HIERARCHY_BONE_MERGE;
    if (LookupAttachmentToken(this, nAttachName))
        return HIERARCHY_ATTACHMENT;
    const CModelSkeletonData* pBones = GetModel(this)->GetSkeleton();
    if (pBones->FindBone(nAttachName) >= 0)
        return HIERARCHY_BONE;
    return HIERARCHY_ABSORIGIN;
}
