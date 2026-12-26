// src: RTTI (.?AVCGenerateMipsProceduralLayer@@ in client.dll:0x078360)
// Reconstructed CGenerateMipsProceduralLayer::RenderLayer.

#include "../../include/source2/client_generate_mips_procedural_layer.h"

void CGenerateMipsProceduralLayer::RenderLayer(void* pContext, void* pCmdList) {
    (void)pContext;
    CGenMipsResourceBinding* hTex = m_hTexture.m_pBinding;
    g_pGenMipsRenderDevice->GenerateMips(pCmdList, hTex);
}
