// client.dll:0x64dd70: CDACClientCore, vtable slot 2 (RTTI .?AVCDACClientCore@@)
#include "source2/client_dac_client_core.h"
#include "source2/client_rendering_pipelines.h"

void CDACClientCore::ReleaseRenderTarget() {
    if (m_pRenderTarget) {
        g_pPipelineRenderDevice->ReleaseRenderTarget(m_pRenderTarget);
        m_pRenderTarget = nullptr;
    }
}
