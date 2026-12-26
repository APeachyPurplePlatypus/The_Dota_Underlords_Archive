// src: RTTI (.?AVCSignalSemaphoreProceduralLayer@@ in client.dll:0x078440)
// Reconstructed CSignalSemaphoreProceduralLayer::RenderSemaphore.

#include "../../include/source2/client_signal_semaphore_procedural_layer.h"

void CSignalSemaphoreProceduralLayer::RenderSemaphore(void* pUnused, ISemaphoreCmdList* pCmdList, CSemaphoreLayerOutput* pOutput) {
    (void)pUnused;
    pOutput->m_pSemaphore = pCmdList->SignalFenceSemaphore();
}
