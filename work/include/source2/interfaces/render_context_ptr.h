#pragma once
// src: str "WARNING: Trying to create a CRenderContextPtr without a valid ..." in client.dll:0x8e310. guess: member and parameter names.
#include "irendercontext.h"
#include "irenderdevice.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning
__declspec(dllimport) int Plat_GetThreadIndex();           // src: imp:tier0.dll!Plat_GetThreadIndex
}

// A render context for the length of a scope: taken from the device, submitted and given back at the end.
class CRenderContextPtr {
public:
    // src: client.dll:0x8e310; the name goes unused in this build
    CRenderContextPtr(int nType, int nFlags, IRenderDevice* pRenderDevice, const char* pszDebugName) {
        RenderPassTargets_t targets;
        IRenderContext* pRenderContext = pRenderDevice->GetRenderContext(nType, nFlags, 0);
        m_pRenderDevice = pRenderDevice;
        if (!pRenderContext) {
            Warning("WARNING: Trying to create a CRenderContextPtr without a valid context.\n");
            return;
        }
        m_pRenderContext = pRenderContext;
        pRenderContext->SetThreadIndex(Plat_GetThreadIndex());
        m_pRenderContext->BeginRenderPass(targets);
    }
    // src: client.dll:0x735370
    CRenderContextPtr(int nType, IRenderDevice* pRenderDevice, const RenderPassTargets_t& targets) {
        IRenderContext* pRenderContext = pRenderDevice->GetRenderContext(nType, 0, 0);
        m_pRenderDevice = pRenderDevice;
        if (!pRenderContext) {
            Warning("WARNING: Trying to create a CRenderContextPtr without a valid context.\n");
            return;
        }
        m_pRenderContext = pRenderContext;
        pRenderContext->SetThreadIndex(Plat_GetThreadIndex());
        m_pRenderContext->BeginRenderPass(targets);
    }

    ~CRenderContextPtr() {
        m_pRenderContext->Submit();
        m_pRenderDevice->ReleaseRenderContext(m_pRenderContext);
    }

    IRenderContext* operator->() const { return m_pRenderContext; }

    IRenderContext* m_pRenderContext; // +0x00
    IRenderDevice* m_pRenderDevice;   // +0x08
};
static_assert(sizeof(CRenderContextPtr) == 0x10, "CRenderContextPtr size");
