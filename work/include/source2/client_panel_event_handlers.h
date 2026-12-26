#pragma once
// src: imp (KERNEL32.dll!GetSystemInfo)
//      disasm client.dll:0x6ba2d0, 0x15cd00, 0x13dee0, 0x7a24d0, 0x0f3880, 0x9473f0, 0x073aa0
// Canonical Source 2 client zero-filler utility & event-forwarding helpers
// (reads frozen client_entities.h & tier1_containers.h 100% read-only;
//  uses Windows SDK <windows.h> SYSTEM_INFO; 0 filler arrays, 0 pad virtuals, 0 ODR).

#include <stddef.h>
#include <stdint.h>
#include <windows.h>

#include "source2/client_entities.h"
#include "source2/tier1_containers.h"
#include "source2/client_panorama_tempents_ops.h"

struct CClientStringPair {
    CUtlString m_First;  // +0x00
    CUtlString m_Second; // +0x08

    ~CClientStringPair(); // src: client.dll:0x6ba2d0 (49 B)
};
static_assert(sizeof(CClientStringPair) == 0x10, "CClientStringPair size");

extern uint8_t g_nClientLocalPlayerSlot; // src: client.dll:0x115a7d9
extern uint64_t g_ClientSlotActionCtx;   // src: client.dll:0x10af378
extern void Client_TriggerSlotAction(void* pCtx, int32_t nAction); // src: client.dll:0x6cc5b0
bool Client_OnPlayerSlotFlagEvent(void* a, void* b, void* c, void* d, uint8_t nSlot, bool bActive); // src: client.dll:0x15cd00 (48 B)

extern uint64_t g_ClientPanelItemRegistry; // src: client.dll:0x1158aa0
extern int32_t g_nClientActivePanelId;     // src: client.dll:0x1158c54
extern void ClientPanelReg_ResetId(void* pReg, int32_t nId, int32_t nFlags); // src: client.dll:0x655c70
bool Client_OnResetMatchingPanelId(void* pUnused, int32_t nPanelId); // src: client.dll:0x13dee0 (38 B)

extern void Client_ApplyOriginVector(void* pTarget, const Vector* pVec); // src: client.dll:0x71d9a0
bool Client_SetFallbackOrigin(void* pUnused, void* pTarget, void* pUnused2, const Vector* const* ppVec); // src: client.dll:0x7a24d0 (36 B)

extern void Client_ApplyThreeFlags(void* pObj, uint32_t nVal, bool bFlagA, bool bFlagB); // src: client.dll:0x0f3690
bool Client_ForwardThreeFlags(void* pObj, void* pUnused, uint32_t nVal, bool bFlagA, bool bFlagB); // src: client.dll:0x0f3880 (33 B)

extern void Client_ForwardFiveImpl(void* a, void* b, void* c, void* d, void* e, void* f); // src: client.dll:0x9470f0
void Client_ForwardFiveWithNull(void* a, void* b, void* c, void* d, void* e); // src: client.dll:0x9473f0 (33 B)

extern uint64_t g_nClientSystemAllocGranularity; // src: client.dll:0x112e280
void Client_QuerySystemAllocGranularity(); // src: client.dll:0x073aa0 (31 B)

