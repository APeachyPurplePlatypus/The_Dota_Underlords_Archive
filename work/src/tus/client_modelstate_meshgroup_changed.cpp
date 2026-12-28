// Link-time (/GL) group: CModelState::skeletonMeshGroupMaskChanged (client.dll:0x7708d0),
// linked with CRenderCallbackManager::MarkChanged (client.dll:0x2d3040), whose object argument the link drops.
// src: client.dll:0x7708d0 (registered change callback "skeletonMeshGroupMaskChanged" at client.dll:0x3114e2)

#include "source2/client_entities.h"
#include "source2/client_modelstate_helpers.h"
#include "source2/client_render_callbacks.h"
#include "source2/client_wrapped_interpolated_var.h"

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

void CModelState::skeletonMeshGroupMaskChanged(C_BaseEntity* pEntity, const uint64_t* pNewValue) {
    if (m_MeshGroupMask == *pNewValue) {
        return;
    }
    ModelState_UpdateModelInfo(this);
    if (!m_bKeepMeshGroupMask) {
        if (m_MeshGroupMask != *pNewValue) {
            m_MeshGroupMask = *pNewValue;
        }
    }
    if (g_InterpContextStack.Count() == 0 || g_InterpContextStack.Tail().m_nMode != -1) {
        ClientEntity_AddToInterpolationList(pEntity, 1);
    }
    RenderCallbackEntry_t* pEntry = static_cast<RenderCallbackEntry_t*>(m_hRenderCallback);
    if (pEntry) {
        uint64_t nMask = m_MeshGroupMask;
        switch (pEntry->m_nLayer) {
        case 0:
            pEntry->m_nLayer0MeshGroupMask = nMask;
            break;
        case 1:
        case 2:
            pEntry->m_nMeshGroupMask = nMask;
            break;
        }
        RenderCallbackEntry_t* pEntry2 = static_cast<RenderCallbackEntry_t*>(m_hRenderCallback);
        if (pEntry2->m_bEnabled && pEntry2->m_bRegistered) {
            g_RenderCallbackManager.MarkChanged(pEntry2);
        }
    }
}
