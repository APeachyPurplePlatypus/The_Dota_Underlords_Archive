#pragma once
// src: RTTI (.?AVCEntFireAutoCompletionFunctor@@ in server.dll, COL off=0x0);
//      imp (tier0.dll!g_pMemAlloc);
//      reads tier0_memalloc.h read-only.
// Standalone Source 2 server CEntFireAutoCompletionFunctor header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "tier0_memalloc.h"

struct CEntFireVariant {
    void* m_pData;        // +0x00
    uint16_t m_nType;     // +0x08
    uint16_t m_nFlags;    // +0x0a
    uint32_t m_nReserved; // +0x0c

    ~CEntFireVariant() {
        if (m_nFlags & 1u) {
            g_pMemAlloc->Free(m_pData);
            m_nFlags &= 0xfffeu;
        }
        m_pData = nullptr;
        m_nType = 0;
    }
};
static_assert(sizeof(CEntFireVariant) == 0x10, "CEntFireVariant size");

class CEntFireEntitySystem {
public:
    void QueueEvent(int32_t nEventType, const char* pszTarget, const char* pszAction,
                    void* pActivator, void* pCaller, const CEntFireVariant* pParam,
                    float flDelay, int32_t nExtra); // src: server.dll:0xb1e140
};

extern CEntFireEntitySystem* g_pEntFireEntitySystem; // src: server.dll:0x12538a0

void Server_EntFireCopyVariant(const CEntFireVariant* pSrc, CEntFireVariant* pDst); // src: server.dll:0x0a3130

// ---- CEntFireAutoCompletionFunctor (server.dll:0x7db720) ----
class CEntFireAutoCompletionFunctor {
public:
    void QueueEntityInput(const char* pszTarget, const char* pszAction, CEntFireVariant param,
                          float flDelay, void* pActivator, void* pCaller); // server.dll:0x7db720 (232 B)
};
