// Link-time (/GL) group: C_BaseEntity::GetOrCreateRenderAttributes (client.dll:0x7cbc40) with
// CRenderCallbackManager::MarkChanged (client.dll:0x2d3040), whose object argument the link drops.
// src: client.dll:0x7cbc40 (called from C_BaseModelEntity::OnRenderAttributesChanged 0x602020 and Panorama helpers)
#include "source2/client_render_callbacks.h"
#include "source2/client_render_attributes.h"

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

// client.dll:0x7cbc40 (314 B, chained 3 chunks)
// src: guess - C_BaseEntity::GetOrCreateRenderAttributes
CEntityRenderAttributes* GetOrCreateRenderAttributes(C_BaseEntity* pEntity) {
    if (!pEntity->m_pRenderAttributes) {
        pEntity->m_pRenderAttributes = new CEntityRenderAttributes();
    }
    if (pEntity->m_pRenderComponent)
        MarkRenderCallbacksChanged(pEntity->m_pRenderComponent);
    return pEntity->m_pRenderAttributes;
}
