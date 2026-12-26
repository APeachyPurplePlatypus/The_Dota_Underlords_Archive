// src: RTTI (CDebugOverlayGameSystem), server.dll:0x7115a0 (63 B)
#include <cstdint>

extern void* g_pDebugOverlaySource_7115a0; // 0x126e5b0
extern void* g_pDebugOverlayGlobalA_7115a0; // 0x12b36a0
extern void* g_pDebugOverlayGlobalB_7115a0; // 0x12b6380

class IDebugOverlayImpl_7115a0 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void SetContext(void* pCtx); // +0x20
};

class CDebugOverlayGameSystem_7115a0 {
public:
    void SetOverlayActive(void* pCtx, bool bActive);

    uint8_t m_aHead[0x18];
    IDebugOverlayImpl_7115a0* m_pOverlay; // +0x18
    uint8_t m_aMid[0x11];
    bool m_bActive;                       // +0x31
};

void CDebugOverlayGameSystem_7115a0::SetOverlayActive(void* pCtx, bool bActive) {
    m_pOverlay->SetContext(pCtx);
    void* pSrc = g_pDebugOverlaySource_7115a0;
    m_bActive = bActive;
    g_pDebugOverlayGlobalA_7115a0 = pSrc;
    g_pDebugOverlayGlobalB_7115a0 = pSrc;
}
