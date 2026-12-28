// src: RTTI (.?AVCPrediction@@ in client.dll, vtable 0xe8e738; .?AVIVConCommDataReceived@@, vtable 0xe8e818;
//      str "preentitypacketrec:exec %d->%d [ack %d]" @ 0xe8d818)
// Reconstructed Source 2 CTier4AppSystem & CPrediction straight-line virtual methods (5 RVAs):
//   CTier4AppSystem: Disconnect (0x65f8c0, 56 B), Reconnect (0x086930, 51 B).
//   CPrediction: Shutdown (0x87ec00, 68 B), PreEntityPacketReceived (0x87f5d0, 92 B),
//     OnVConCommDataReceived (0x8831f0, 101 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/client_prediction.h"
#include "source2/tier0_memalloc.h"

struct CAppSystemHelpers {
    static void DisconnectTier1Libraries();                                                 // src: client.dll:0xc063b0
    static void ConnectTier2Libraries(CreateInterfaceFn* pFactories, int nCount);           // src: client.dll:0xc22b70
    static void DisconnectTier2Libraries();                                                 // src: client.dll:0xc22bb0
    static void DisconnectBaseAppSystem(void* pFactory, int32_t nFlags);                    // src: client.dll:0xc22c00
    static void ReconnectTier1(CreateInterfaceFn pFactory, const char* pszInterfaceName);   // src: client.dll:0xaa6f80
    static void ShutdownPredictionSubSystemB();                                             // src: client.dll:0xbf9e60
    static void FlushPredictionLog();                                                       // src: client.dll:0x325f60
};

extern void* g_pPredictionSubSystemB; // src: client.dll:0x111bb48

struct CScopedPredictionLog {
    bool m_bActive;

    CScopedPredictionLog(int nLevel, const char* pszFmt, ...); // src: client.dll:0x7c2920
    ~CScopedPredictionLog() {
        if (m_bActive) {
            CAppSystemHelpers::FlushPredictionLog();
        }
    }
};
static_assert(sizeof(CScopedPredictionLog) == 1, "CScopedPredictionLog size");

// Disassembly-verified CPredictionCopyState / CUtlSymbolTable (client.dll:0x87eb87, 0x87ec50)
struct CPredictionCopyState {
    int32_t m_nSymbolCount;        // +0x00
    int32_t m_nTableFlags;         // +0x04
    void* m_pStringList;           // +0x08
    int32_t m_nStringAlloc;        // +0x10
    int32_t m_nStringGrow;         // +0x14
    void (*m_pfnLessFunc)();       // +0x18 (CUtlRBTree comparator)
    void* m_pTreeNodes;            // +0x20
    int32_t m_nTreeAlloc;          // +0x28
    int32_t m_nTreeGrow;           // +0x2c
    int32_t m_nRootNode;           // +0x30 (-1)
    int32_t m_nTreeNumElements;    // +0x34
    int32_t m_nFirstFree;          // +0x38 (-1)
    int32_t m_nLastAlloc;          // +0x3c (-1)
    void* m_pElementsMirror;       // +0x40

    void DestroyState(); // src: client.dll:0x87ec50
};
static_assert(sizeof(CPredictionCopyState) == 0x48, "CPredictionCopyState size");

template <class IInterface, int ConVarFlag>
void CTier4AppSystem<IInterface, ConVarFlag>::Disconnect() {
    CAppSystemHelpers::DisconnectBaseAppSystem(this->m_vecSchemaRegistrations.Base(), this->m_vecSchemaRegistrations.Count());
    while (this->m_nSchemaConnectCount > 0) {
        CAppSystemHelpers::DisconnectTier2Libraries();
        --this->m_nSchemaConnectCount;
    }
    CAppSystemHelpers::DisconnectTier1Libraries();
}

template <class IInterface, int ConVarFlag>
void CTier4AppSystem<IInterface, ConVarFlag>::Reconnect(CreateInterfaceFn factory, const char* pInterfaceName) {
    CAppSystemHelpers::ReconnectTier1(factory, pInterfaceName);
    CAppSystemHelpers::ConnectTier2Libraries(&factory, 1);
    ++this->m_nSchemaConnectCount;
}

template class CTier4AppSystem<IPrediction, 0>;

// client.dll:0x87ec00 (68 B, slot 4)
void CPrediction::Shutdown() {
    if (g_pPredictionSubSystemB) {
        CAppSystemHelpers::ShutdownPredictionSubSystemB();
    }
    CPredictionCopyState* pState = m_pCopyState;
    if (pState) {
        pState->DestroyState();
        operator delete(pState, sizeof(CPredictionCopyState));
    }
}

// client.dll:0x87f5d0 (92 B, slot 12)
void CPrediction::PreEntityPacketReceived(int nLastExecuted) {
    int nPrevious = m_nLastExecutedCommand;
    int nDiff = nLastExecuted - nPrevious;
    int nAcknowledged = (nDiff >= 0) ? nDiff : 0;
    m_nCommandsAcknowledged = nAcknowledged;
    CScopedPredictionLog scope(0, "preentitypacketrec:exec %d->%d [ack %d]", nPrevious, nLastExecuted, nAcknowledged);
    m_nLastExecutedCommand = nLastExecuted;
}

// client.dll:0x8831f0 (101 B, IVConCommDataReceived slot 0)
bool CPrediction::OnVConCommDataReceived(uint32_t nTag, uint16_t nVersion, int nSize, PredictionDemoPacket_t* pPacket) {
    (void)nTag;
    (void)nSize;
    bool bHandled = false;
    if (nVersion == 1) {
        m_nDemoFlag = pPacket->m_nDemoFlag;
        int32_t nCount = static_cast<int32_t>(_byteswap_ulong(pPacket->m_nBigEndianCount));
        m_nDemoCount = nCount;
        if (nCount > m_pCopyState->m_nSymbolCount) {
            m_nDemoCount = 0;
            m_bDemoOverflow = true;
        }
        bHandled = true;
    }
    g_pMemAlloc->Free(pPacket);
    return bHandled;
}
