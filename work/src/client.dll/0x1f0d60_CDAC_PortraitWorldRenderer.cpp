// src: RTTI (.?AVCDAC_PortraitWorldRenderer@@ in client.dll:0x1f0d60, 0x1f38d0)
// Reconstructed CDAC_PortraitWorldRenderer::~CDAC_PortraitWorldRenderer & RenderToBounds.

#include "../../include/source2/client_dac_portrait_world_renderer.h"

CDAC_PortraitWorldRenderer::~CDAC_PortraitWorldRenderer() {
    if (m_pResource) {
        m_pResource->Release();
        m_pResource = nullptr;
    }
}

void CDAC_PortraitWorldRenderer::RenderToBounds(
    void* pSceneA,
    void* pSceneB,
    const CPortraitRenderParams* pParams,
    float flX0,
    float flY0,
    float flX1,
    float flY1) {
    CPortraitViewportRect rect = pParams->m_Rect;
    rect.m_nX = static_cast<int32_t>(flX0);
    rect.m_nY = static_cast<int32_t>(flY0);
    rect.m_nWidth = static_cast<int32_t>(flX1 - flX0);
    rect.m_nHeight = static_cast<int32_t>(flY1 - flY0);
    RenderScene(m_pRenderTarget, pSceneA, pSceneB, pParams, &rect);
}
