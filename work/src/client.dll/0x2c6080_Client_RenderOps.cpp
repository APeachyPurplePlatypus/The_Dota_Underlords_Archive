// src: RTTI (.?AVCRender@@ in client.dll, vtable 0xd771b8);
//      imp:tier0.dll!g_pMemAlloc;
//      reads frozen work/include/source2/server_render.h read-only (2-DLL twin of server.dll:0x4033b0..0x4036f0).
// Reconstructed Source 2 client CRender methods (3 unchained fns / 758 B):
//   Push2DView (0x2c6080, 198 B), PopView (0x2c6150, 362 B), WorldToScreen (0x2c63c0, 198 B, exact-refs).
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_render.h"

// client.dll:0x2c63c0 (198 B, slot 1, exact-refs)
bool CRender::WorldToScreen(const Vector& vWorld, Vector* pScreen) {
    bool bClipped = ScreenTransform(vWorld, pScreen);
    pScreen->x = (pScreen->x + 1.0f) * 0.5f * static_cast<float>(m_ViewStack.Top().m_View.m_nWidth)
        + static_cast<float>(m_ViewStack.Top().m_View.m_nX);
    pScreen->y = (pScreen->y + 1.0f) * 0.5f * static_cast<float>(m_ViewStack.Top().m_View.m_nHeight)
        + static_cast<float>(m_ViewStack.Top().m_View.m_nY);
    return bClipped;
}

// client.dll:0x2c5520 (366 B, slot 2)
void CRender::Push3DView(
    const CRenderViewSetup& view,
    int32_t nFlags,
    void* pRenderTarget,
    void* pFrustum) {
    (void)pRenderTarget;
    (void)pFrustum;
    int32_t nIdx = m_ViewStack.AddToTail();
    m_ViewStack.m_pMemory[nIdx].m_View.CopyFrom(view);
    m_ViewStack.m_pMemory[nIdx].m_bIs2DView = false;
    m_ViewStack.m_pMemory[nIdx].m_bNoDraw = (nFlags & 8) != 0;
    CRenderViewSetup& topView = m_ViewStack.m_pMemory[nIdx].m_View;
    if (topView.m_flAspectRatio == 0.0f) {
        topView.m_flAspectRatio = topView.m_nHeight != 0
            ? static_cast<float>(topView.m_nWidth) / static_cast<float>(topView.m_nHeight)
            : 1.0f;
    }
    CRenderViewStackEntry& top = m_ViewStack.Top();
    topView.m_flAspectRatio = ComputeRenderViewMatrices(
        &top.m_matrixWorldToView, &top.m_matrixViewToProjection, &top.m_matrixWorldToProjection, topView);
    Server_RenderMatrixCopy(m_matrixWorldToView, m_ViewStack.Top().m_matrixWorldToView);
    Server_RenderMatrixCopy(m_matrixViewToProjection, m_ViewStack.Top().m_matrixViewToProjection);
    Server_RenderMatrixCopy(m_matrixWorldToProjection, m_ViewStack.Top().m_matrixWorldToProjection);
}

// client.dll:0x2c6080 (198 B, slot 3)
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

// client.dll:0x2c6150 (362 B, slot 4)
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
