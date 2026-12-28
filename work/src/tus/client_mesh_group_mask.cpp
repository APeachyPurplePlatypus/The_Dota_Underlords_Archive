// Link-time (/GL) group: the function that sets the mesh group mask of an entity's model state, linked with
// CRenderCallbackManager::MarkChanged (client.dll:0x2d3040), whose object argument the link drops.
// src: 0x7708d0 (field change callback "skeletonMeshGroupMaskChanged", registered at client.dll:0x3114e2) has the same steps
#include "source2/client_entity_model.h"
#include "source2/client_render_callbacks.h"
#include "source2/client_wrapped_interpolated_var.h"

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

void OnModelStateModelChanged(CModelState* pModelState);        // src: client.dll:0x7709b0 guess: name
void EntityStateChanged(C_BaseEntity* pOwner, int nChangeType); // src: client.dll:0x262c50 guess: name

// The entry keeps the mask in a place that depends on its layer. guess: name
static inline void SetEntryMeshGroupMask(void* hRenderCallback, uint64_t nMeshGroupMask) {
    RenderCallbackEntry_t* pEntry = static_cast<RenderCallbackEntry_t*>(hRenderCallback);
    switch (pEntry->m_nLayer) {
    case 0:
        pEntry->m_nLayer0MeshGroupMask = nMeshGroupMask;
        break;
    case 1:
    case 2:
        pEntry->m_nMeshGroupMask = nMeshGroupMask;
        break;
    }
}

// client.dll:0x600660 (310 B)
// The change callback of CModelState (client.dll:0x7708d0) has the same steps from the test of the mask on; it also leaves the mask
// alone when the flag at +0x232 of the model state is set, which this function does not test.
void C_BaseModelEntity::SetMeshGroupMask(uint64_t nMask) {
    CBodyComponentPtr* pBody = GetBodyComponent(this);
    if (!pBody)
        return;
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pBody->m_pSceneNode->GetSkeletonForAnim());
    if ((pSkeleton ? pSkeleton->m_modelState.m_MeshGroupMask : 0) == nMask)
        return;
    pSkeleton = static_cast<CSkeletonInstance*>(pBody->m_pSceneNode->GetSkeletonForAnim());
    if (!pSkeleton)
        return;
    CModelState* pModelState = &pSkeleton->m_modelState;
    C_BaseEntity* pOwner = static_cast<C_BaseEntity*>(pSkeleton->m_pOwner);
    if (pModelState->m_MeshGroupMask == nMask)
        return;
    OnModelStateModelChanged(pModelState);
    if (pModelState->m_MeshGroupMask != nMask)
        pModelState->m_MeshGroupMask = nMask;
    if (g_InterpContextStack.Count() == 0 || g_InterpContextStack.Tail().m_nMode != -1)
        EntityStateChanged(pOwner, 1);
    if (pModelState->m_hRenderCallback) {
        SetEntryMeshGroupMask(pModelState->m_hRenderCallback, pModelState->m_MeshGroupMask);
        RenderCallbackEntry_t* pEntry = static_cast<RenderCallbackEntry_t*>(pModelState->m_hRenderCallback);
        if (pEntry->m_bEnabled && pEntry->m_bRegistered)
            g_RenderCallbackManager.MarkChanged(pEntry);
    }
}
