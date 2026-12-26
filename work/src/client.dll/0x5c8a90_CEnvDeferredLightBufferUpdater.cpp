// src: RTTI (.?AVCEnvDeferredLightBufferUpdater@@ in client.dll:0x5c8a90)
// Reconstructed CEnvDeferredLightBufferUpdater::UpdateBuffer.

#include "../../include/source2/client_env_deferred_light_buffer_updater.h"

void CEnvDeferredLightBufferUpdater::UpdateBuffer(void* pUnused, IDeferredLightUploadContext* pCtx) {
    (void)pUnused;
    int32_t nCount = (m_nLightCount < 0xFF) ? m_nLightCount : 0xFF;
    m_nUploadedCount = nCount;
    memset(&m_Entries[nCount], 0, sizeof(CDeferredLightGpuEntry));
    pCtx->UploadBuffer(m_pGpuBuffer, &m_nUploadedCount, 0xA010u);
}
