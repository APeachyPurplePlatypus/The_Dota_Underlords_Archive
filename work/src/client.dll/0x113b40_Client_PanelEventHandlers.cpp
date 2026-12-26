// src: imp (KERNEL32.dll!GetSystemInfo)
//      disasm client.dll:0x6ba2d0, 0x15cd00, 0x13dee0, 0x7a24d0, 0x0f3880, 0x9473f0, 0x073aa0
// Canonical Source 2 client zero-filler utility & event-forwarding helpers.

#include "source2/client_panel_event_handlers.h"

CClientStringPair::~CClientStringPair() {
    // m_Second, then m_First: CUtlString's inline destructor (tier1/utlstring.h)
}

bool Client_OnPlayerSlotFlagEvent(void* a, void* b, void* c, void* d, uint8_t nSlot, bool bActive) {
    (void)a;
    (void)b;
    (void)c;
    (void)d;
    if (nSlot == g_nClientLocalPlayerSlot && bActive) {
        Client_TriggerSlotAction(&g_ClientSlotActionCtx, 10);
    }
    return true;
}

bool Client_OnResetMatchingPanelId(void* pUnused, int32_t nPanelId) {
    (void)pUnused;
    if (g_nClientActivePanelId == nPanelId) {
        ClientPanelReg_ResetId(&g_ClientPanelItemRegistry, -1, 0);
    }
    return true;
}

bool Client_SetFallbackOrigin(void* pUnused, void* pTarget, void* pUnused2, const Vector* const* ppVec) {
    (void)pUnused;
    (void)pUnused2;
    const Vector* pVec = *ppVec ? *ppVec : &vec3_origin;
    Client_ApplyOriginVector(pTarget, pVec);
    return true;
}

bool Client_ForwardThreeFlags(void* pObj, void* pUnused, uint32_t nVal, bool bFlagA, bool bFlagB) {
    (void)pUnused;
    Client_ApplyThreeFlags(pObj, nVal, bFlagA, bFlagB);
    return true;
}

void Client_ForwardFiveWithNull(void* a, void* b, void* c, void* d, void* e) {
    Client_ForwardFiveImpl(a, b, c, d, e, nullptr);
}

void Client_QuerySystemAllocGranularity() {
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    g_nClientSystemAllocGranularity = sysInfo.dwAllocationGranularity;
}
