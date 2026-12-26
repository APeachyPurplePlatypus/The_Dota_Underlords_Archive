// Link-time (/GL) group: C_BaseModelEntity::OnModelChanged, linked with CRenderCallbackManager::MarkChanged
// (client.dll:0x2d3040), whose object argument the link drops.
// src: RTTI .?AVC_BaseModelEntity@@ slot 209; the field change record at client.dll:0x2fb306 names the same address "OnLightGroupChanged"
// The class data description (client.dll:0x600f90) gives m_LightGroup the type 38, FIELD_UTLSTRINGTOKEN. With uint32_t the
// element count is loaded before the light group; with CUtlStringToken the order is the shipped one.
#include "source2/client_render_callbacks.h"

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

// client.dll:0x3031a0 (110 B); the last call of SetModel (client.dll:0x60021f)
void C_BaseModelEntity::OnModelChanged() {
    if (m_pRenderComponent)
        SetRenderCallbacksLightGroup(m_pRenderComponent, CUtlStringToken{ m_LightGroup });
}
