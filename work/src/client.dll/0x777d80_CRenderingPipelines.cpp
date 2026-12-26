// src: RTTI (.?AVCRenderingPipelineDota@@, .?AVCRenderingPipelineDac@@ in client.dll:0x777d80, 0x777e30)
// Reconstructed CRenderingPipelineDac::Shutdown and CRenderingPipelineDota::Shutdown.

#include "../../include/source2/client_rendering_pipelines.h"

void CRenderingPipelineDac::Shutdown() {
    g_pPipelineSceneRegistry->UnregisterPipelineDesc(&m_PipelineDesc);
    if (m_pRenderTarget) {
        g_pPipelineRenderDevice->ReleaseRenderTarget(m_pRenderTarget);
        m_pRenderTarget = nullptr;
    }
    g_pRenderDevice->ReleaseInputLayout(g_hPipelineCommonInputLayout);
}

void CRenderingPipelineDota::Shutdown() {
    g_pPipelineSceneRegistry->UnregisterPipelineDesc(&m_PipelineDesc);
    if (m_pExtraResource) {
        g_pRenderDevice->DestroyConstantBuffer(m_pExtraResource);
        m_pExtraResource = nullptr;
    }
    if (m_pRenderTarget) {
        g_pPipelineRenderDevice->ReleaseRenderTarget(m_pRenderTarget);
        m_pRenderTarget = nullptr;
    }
    g_pRenderDevice->ReleaseInputLayout(g_hPipelineCommonInputLayout);
}
