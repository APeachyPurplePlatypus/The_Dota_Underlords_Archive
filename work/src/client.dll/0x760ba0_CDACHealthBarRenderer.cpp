// src: RTTI (.?AVCDACHealthBarRenderer@@ in client.dll:0x760ba0)
// Reconstructed CDACHealthBarRenderer::Render.

#include "../../include/source2/client_dac_health_bar_renderer.h"

void CDACHealthBarRenderer::Render(CHealthBarSceneView* pView, void* pTarget) {
    HealthBar_SetView(m_pRenderCtx, &pView->m_ViewData298);
    HealthBar_SubmitDraw(m_pRenderCtx, pTarget, &m_RenderParams);
}
