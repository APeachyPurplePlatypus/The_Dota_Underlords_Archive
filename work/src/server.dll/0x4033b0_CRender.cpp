// src: RTTI (.?AVCRender@@ in server.dll, COL off=0x0);
//      imp:tier0.dll!g_pMemAlloc;
//      reads work/include/source2/server_render.h.
// Reconstructed Source 2 server CRender methods (3 RVAs / 758 B):
//   WorldToScreen (0x4036f0, 198 B), Push2DView (0x4033b0, 198 B), PopView (0x403480, 362 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_render.h"

// server.dll:0x4036f0 (198 B, slot 1)
bool CRender::WorldToScreen(const Vector& vWorld, Vector* pScreen) {
    bool bClipped = ScreenTransform(vWorld, pScreen);
    pScreen->x = (pScreen->x + 1.0f) * 0.5f * static_cast<float>(m_ViewStack.Top().m_View.m_nWidth)
        + static_cast<float>(m_ViewStack.Top().m_View.m_nX);
    pScreen->y = (pScreen->y + 1.0f) * 0.5f * static_cast<float>(m_ViewStack.Top().m_View.m_nHeight)
        + static_cast<float>(m_ViewStack.Top().m_View.m_nY);
    return bClipped;
}

// server.dll:0x4033b0 (198 B, slot 3)
void CRender::Push2DView(
    const CRenderViewSetup& view,
    int32_t nFlags,
    void* pRenderTarget,
    void* pFrustum) {
    (void)pRenderTarget;
    (void)pFrustum;
    int32_t nIdx = m_ViewStack.AddToTail();
    m_ViewStack.m_pMemory[nIdx].m_View.CopyFrom(view);
    m_ViewStack.m_pMemory[nIdx].m_bIs2DView = true;
    m_ViewStack.m_pMemory[nIdx].m_bNoDraw = (nFlags & 8) != 0;
    Server_RenderMatrixCopy(m_ViewStack.m_pMemory[nIdx].m_matrixWorldToView, m_matrixWorldToView);
    Server_RenderMatrixCopy(m_ViewStack.m_pMemory[nIdx].m_matrixViewToProjection, m_matrixViewToProjection);
    Server_RenderMatrixCopy(m_ViewStack.m_pMemory[nIdx].m_matrixWorldToProjection, m_matrixWorldToProjection);
}

// server.dll:0x403480 (362 B, slot 4)
void CRender::PopView(void* pFrustum) {
    (void)pFrustum;
    int32_t nOldCount = m_ViewStack.m_Size;
    m_ViewStack.Pop();
    if (nOldCount > 1 && !m_ViewStack.Top().m_bIs2DView) {
        Server_RenderMatrixCopy(m_matrixWorldToView, m_ViewStack.Top().m_matrixWorldToView);
        Server_RenderMatrixCopy(m_matrixViewToProjection, m_ViewStack.Top().m_matrixViewToProjection);
        Server_RenderMatrixCopy(m_matrixWorldToProjection, m_ViewStack.Top().m_matrixWorldToProjection);
    }
}
