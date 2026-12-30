// src: RTTI (.?AVC_ServerRagdoll@@, .?AVC_ServerRagdollAttached@@ in client.dll:0x8929c0)
//      str "cloth_stiffness_on_ragdoll" @ 0xe94548
// Reconstructed C_ServerRagdoll::OnPostDataChanged (client.dll:0x8929c0, 509 B, 4 chunks).

#include "source2/client_server_ragdoll.h"
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#endif
#include "source2/tier1/kv3.h"
#include "source2/client_entity_handle_lookup.h"
#include "source2/client_glow_object_manager.h"
#include "source2/client_softbody_attr_executor.h"

static inline C_BaseEntity* LookupClientEntityByValue(CEntityHandle hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int nEntry = EntityHandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = g_pClientEntityList->m_pIdentityChunks[nEntry / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nEntry % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index)
        return nullptr;
    return reinterpret_cast<C_BaseEntity*>(pIdentity->m_pInstance);
}

void C_ServerRagdoll::OnPostDataChanged(uint32_t nUpdateType) {
    ServerRagdoll_BaseOnPostDataChanged(this, nUpdateType);
    AddToEntityList(1, 0);
    if (nUpdateType > 1u) {
        void* pModel = GetModel();
        if (pModel) {
            m_bIsStaticProp = ((ServerRagdoll_GetModelFlags(pModel) >> 10) & 1u) == 0;
        }
        m_bInitModelEffects = true;
        AddToEntityList(1, 0);
        BaseAnimatingPostModel();
    }
    BuildRagdollBoneOrder();
    void* pModel = GetModel();
    if (pModel) {
        float flStiffness = ServerRagdoll_GetModelKeyValues(pModel)->GetMemberFloat(
            CKV3MemberName(0x12e77f62u, "cloth_stiffness_on_ragdoll"), 0.0f);
        if (flStiffness > 0.0f) {
            CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
            ISoftbodyAttrTarget* pCloth = reinterpret_cast<ISoftbodyAttrTarget*>(pSkeleton->m_modelState.m_pSkeletonSource);
            if (pCloth) {
                pCloth->SetSoftbodyStiffness(true, flStiffness, 1.0f, 0);
            }
        }
    }
    C_BaseModelEntity* pSource = static_cast<C_BaseModelEntity*>(LookupClientEntityByValue(m_hRagdollSource));
    if (pSource) {
        g_pGlowObjectManager->TransferEntityDecals(GetEntityRefEHandle(pSource), GetEntityRefEHandle(this));
        m_nDecalsAdded = pSource->m_nDecalsAdded;
        pSource->m_nDecalsAdded = 0;
    }
}
