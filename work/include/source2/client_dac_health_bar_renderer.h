#pragma once
// src: RTTI (.?AVCDACHealthBarRenderer@@ in client.dll:0x760ba0)
// Canonical Source 2 CDACHealthBarRenderer header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

struct CHealthBarSceneView {
    uint8_t m_Opaque00[0x298]; // +0x000..+0x298 // RULE-EXCEPTION: filler-member, opaque scene view prefix before view data (+0x298)
    uint8_t m_ViewData298;     // +0x298
};
static_assert(offsetof(CHealthBarSceneView, m_ViewData298) == 0x298, "m_ViewData298");

extern void HealthBar_SetView(void* pCtx, void* pViewData);                    // src: client.dll:0xadd830
extern void HealthBar_SubmitDraw(void* pCtx, void* pTarget, void* pParams);    // src: client.dll:0x69c880

class CDACHealthBarRenderer {
public:
    virtual ~CDACHealthBarRenderer() {}
    void* m_pRenderCtx;     // +0x08
    uint8_t m_RenderParams; // +0x10

    void Render(CHealthBarSceneView* pView, void* pTarget); // src: client.dll:0x760ba0
};
static_assert(offsetof(CDACHealthBarRenderer, m_pRenderCtx) == 0x08, "m_pRenderCtx");
static_assert(offsetof(CDACHealthBarRenderer, m_RenderParams) == 0x10, "m_RenderParams");
