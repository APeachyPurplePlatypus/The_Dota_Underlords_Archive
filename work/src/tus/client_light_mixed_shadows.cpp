// Link-time (/GL) group: CLightComponent::MixedShadowsChanged, linked with CRenderCallbackManager::MarkChanged
// (client.dll:0x2d3040), whose object argument the link drops.
// src: str "MixedShadowsChanged" (change callback registered at client.dll:0x313408)
#include "source2/client_light_entity.h"
#include "source2/client_render_callbacks.h"

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

// guess: name
static inline void MarkRenderCallbackChanged(void* hRenderCallback) {
    RenderCallbackEntry_t* pEntry = static_cast<RenderCallbackEntry_t*>(hRenderCallback);
    if (pEntry->m_bEnabled && pEntry->m_bRegistered)
        g_RenderCallbackManager.MarkChanged(pEntry);
}

// client.dll:0x250f20 (101 B)
void CLightComponent::MixedShadowsChanged() {
    m_flMixedShadowsChangeTime = ReadClientCurTime();
    MarkRenderCallbackChanged(m_hRenderCallback);
}
