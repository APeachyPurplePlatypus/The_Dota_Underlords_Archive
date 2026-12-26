// Link-time (/GL) group: what a render component does when the interpolated value m_iv_bEnableRendering is applied, and the
// CRenderGameSystem method it calls for each entry, linked with CRenderCallbackManager::MarkChanged (client.dll:0x2d3040),
// whose object argument the link drops.
// src: 0x252df0 is registered with its getter 0x252de0 for CRenderComponent::m_iv_bEnableRendering (client.dll:0x7d3692)
#include "source2/server_rendergamesystem.h"
#include "source2/client_entities.h"
#include "source2/client_render_callbacks.h"

extern CRenderGameSystem* g_pRenderGameSystem; // src: client.dll:0x1131fd0
void EntityStateChanged(CEntityInstance* pOwner, int nChangeType); // src: client.dll:0x262c50 guess: name

struct EnableRenderingInfo_t { // src: RTTI name; guess: member names
    uint16_t m_nSplitscreenFlags;
    bool m_bEnableRendering;
};

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

// client.dll:0x2c27a0 (55 B). A leaf without .pdata: the comparators cannot check it, so it has no row.
void CRenderGameSystem::SetRenderCallbackSplitscreenFlags(RenderCallbackEntry_t* pEntry, uint32_t nFlags) {
    if (pEntry->m_nSplitscreenFlags != nFlags) {
        pEntry->m_nSplitscreenFlags = nFlags;
        if (pEntry->m_bEnabled && pEntry->m_bRegistered)
            g_RenderCallbackManager.MarkChanged(pEntry);
    }
}

static inline bool IsRenderingEnabled(const CRenderComponent* pRender) { // guess: name
    return pRender->m_bEnableRendering && pRender->m_bInterpolationReadyToDraw;
}

// client.dll:0x252df0 (289 B) guess: name
void SetEnableRenderingInfo(CRenderComponent* pRender, const EnableRenderingInfo_t* pInfo) {
    if (pRender->m_bEnableRendering != pInfo->m_bEnableRendering) {
        bool bWasEnabled = IsRenderingEnabled(pRender);
        pRender->m_bEnableRendering = pInfo->m_bEnableRendering;
        bool bEnabled = IsRenderingEnabled(pRender);
        if (bWasEnabled != bEnabled) {
            int nCount = pRender->m_vecRenderCallbacks.Count();
            for (int i = 0; i < nCount; ++i) {
                RenderCallbackEntry_t* pEntry = static_cast<RenderCallbackEntry_t*>(pRender->m_vecRenderCallbacks[i]);
                if (pEntry->m_bRegistered != bEnabled) {
                    pEntry->m_bRegistered = bEnabled;
                    if (pEntry->m_bEnabled)
                        g_RenderCallbackManager.MarkChanged(pEntry);
                }
            }
        }
        EntityStateChanged(pRender->m_pEntity, 2);
    }
    if (pRender->m_nSplitscreenFlags != pInfo->m_nSplitscreenFlags) {
        pRender->m_nSplitscreenFlags = pInfo->m_nSplitscreenFlags;
        int nCount = pRender->m_vecRenderCallbacks.Count();
        for (int i = 0; i < nCount; ++i)
            g_pRenderGameSystem->SetRenderCallbackSplitscreenFlags(static_cast<RenderCallbackEntry_t*>(pRender->m_vecRenderCallbacks[i]), pRender->m_nSplitscreenFlags);
        EntityStateChanged(pRender->m_pEntity, 2);
    }
}
