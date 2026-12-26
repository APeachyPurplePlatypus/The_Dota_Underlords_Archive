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

#include "../../include/source2/tier0_memalloc.h"

typedef void* (*CreateInterfaceFn)(const char* pName, int* pReturnCode);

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

// Source SDK 2013 prediction.h CPrediction::Split_t (sizeof 0x48)
struct PredictionSplit_t {
    int32_t m_nSplitSlot;                          // +0x00
    bool m_bFirstTimePredicted;                    // +0x04
    int32_t m_nCommandsPredicted;                  // +0x08
    int32_t m_nServerCommandsAcknowledged;         // +0x0c
    int32_t m_nPreviousAckHadErrors;               // +0x10
    float m_flIdealPitch;                          // +0x14
    int32_t m_nLastCommandAcknowledged;            // +0x18
    bool m_bPreviousAckErrorTriggersFullLatchReset;// +0x1c
    void* m_pErrorEntsMemory;                      // +0x20 (CUtlVector<EHANDLE>)
    int32_t m_nErrorEntsAlloc;                     // +0x28
    int32_t m_nErrorEntsGrow;                      // +0x2c
    int32_t m_nErrorEntsSize;                      // +0x30
    bool m_bPerformedTickShift;                    // +0x34
    void* m_pPredictablesList;                     // +0x38
    void* m_pPlayerPredictContext;                 // +0x40
};
static_assert(sizeof(PredictionSplit_t) == 0x48, "PredictionSplit_t size");

// Source SDK 2013 CGlobalVarsBase snapshot saved during prediction (sizeof 0x38)
struct CPredictionSavedGlobals {
    float realtime;                    // +0x00
    int32_t framecount;                // +0x04
    float absoluteframetime;           // +0x08
    float absoluteframestarttimestddev;// +0x0c
    float curtime;                     // +0x10
    float frametime;                   // +0x14
    int32_t maxClients;                // +0x18
    int32_t tickcount;                 // +0x1c
    float interval_per_tick;           // +0x20
    float interpolation_amount;        // +0x24
    int32_t simTicksThisFrame;         // +0x28
    int32_t network_protocol;          // +0x2c
    void* pSaveData;                   // +0x30
};
static_assert(sizeof(CPredictionSavedGlobals) == 0x38, "CPredictionSavedGlobals size");

#pragma pack(push, 1)
struct PredictionDemoPacket_t {
    uint32_t m_nHeader0;        // +0x00
    uint32_t m_nHeader4;        // +0x04
    uint32_t m_nHeader8;        // +0x08
    uint8_t m_nDemoFlag;        // +0x0c
    uint32_t m_nBigEndianCount; // +0x0d
};
#pragma pack(pop)
static_assert(offsetof(PredictionDemoPacket_t, m_nDemoFlag) == 0x0c, "PredictionDemoPacket_t::m_nDemoFlag offset");
static_assert(offsetof(PredictionDemoPacket_t, m_nBigEndianCount) == 0x0d, "PredictionDemoPacket_t::m_nBigEndianCount offset");

class IPrediction {
public:
    virtual bool Connect(CreateInterfaceFn factory) = 0;                       // slot 0
    virtual void Disconnect() = 0;                                             // slot 1
    virtual void* QueryInterface(const char* pInterfaceName) = 0;              // slot 2
    virtual int Init() = 0;                                                    // slot 3
    virtual void Shutdown() = 0;                                               // slot 4
    virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void Reconnect(CreateInterfaceFn factory, const char* pName) = 0;  // slot 8
    virtual void v09() = 0; virtual void v10() = 0; virtual void v11() = 0;
    virtual void PreEntityPacketReceived(int nCommandsAcknowledged) = 0;       // slot 12
};

template <class IInterface, int ConVarFlag = 0>
class CTier4AppSystem : public IInterface {
public:
    void Disconnect() override {
        CAppSystemHelpers::DisconnectBaseAppSystem(m_pFactory, m_nConnectFlags);
        while (m_nTier2ConnectCount > 0) {
            CAppSystemHelpers::DisconnectTier2Libraries();
            --m_nTier2ConnectCount;
        }
        CAppSystemHelpers::DisconnectTier1Libraries();
    }

    void Reconnect(CreateInterfaceFn factory, const char* pInterfaceName) override {
        CAppSystemHelpers::ReconnectTier1(factory, pInterfaceName);
        CAppSystemHelpers::ConnectTier2Libraries(&factory, 1);
        ++m_nTier2ConnectCount;
    }

    int32_t m_nConnectFlags;      // +0x08
    void* m_pFactory;             // +0x10
    void* m_pAppSystemState;      // +0x18
    int32_t m_nTier2ConnectCount; // +0x20
};
static_assert(sizeof(CTier4AppSystem<IPrediction, 0>) == 0x28, "CTier4AppSystem size");

class IVConCommDataReceived {
public:
    virtual bool OnVConCommDataReceived(uint32_t nTag, uint16_t nVersion, int nSize, PredictionDemoPacket_t* pPacket) = 0;
};
static_assert(sizeof(IVConCommDataReceived) == 0x08, "IVConCommDataReceived size");

class CPrediction : public CTier4AppSystem<IPrediction, 0>, public IVConCommDataReceived {
public:
    bool Connect(CreateInterfaceFn factory) override;
    void* QueryInterface(const char* pInterfaceName) override;
    int Init() override;
    void Shutdown() override;
    void v05() override; void v06() override; void v07() override;
    void v09() override; void v10() override; void v11() override;
    void PreEntityPacketReceived(int nCommandsAcknowledged) override;
    bool OnVConCommDataReceived(uint32_t nTag, uint16_t nVersion, int nSize, PredictionDemoPacket_t* pPacket) override;

    // Source SDK 2013 prediction.h CPrediction fields
    uint32_t m_hLastGround;                // +0x30 (EHANDLE)
    int32_t m_nPreviousStartFrame;         // +0x34
    int32_t m_nCommandsPredicted;          // +0x38
    int32_t m_nPreviousAckHadErrors;       // +0x3c
    int32_t m_nIncomingPacketNumber;       // +0x40
    float m_flLastServerWorldTimeStamp;    // +0x44
    PredictionSplit_t m_Split[1];          // +0x48..+0x90
    CPredictionSavedGlobals m_SavedVars;   // +0x90..+0xc8
    bool m_bInPrediction;                  // +0xc8
    bool m_bOldCLPredictValue;             // +0xc9
    bool m_bPredictEnabledB;               // +0xca
    bool m_bPredictEnabledA;               // +0xcb
    bool m_bEnginePaused;                  // +0xcc
    uint8_t m_nDemoFlag;                   // +0xcd (IVConCommDataReceived +0xa5)
    float m_flSavedIdealPitch;             // +0xd0
    int32_t m_nLastPacketSize;             // +0xd4
    int32_t m_nServerTick;                 // +0xd8
    int32_t m_nLastCommandNumber;          // +0xdc
    CPredictionCopyState* m_pCopyState;    // +0xe0 (IVConCommDataReceived +0xb8)
    int32_t m_nDemoCount;                  // +0xe8 (IVConCommDataReceived +0xc0)
    int32_t m_nDemoSequence;               // +0xec
    int32_t m_nDemoAck;                    // +0xf0
    bool m_bDemoOverflow;                  // +0xf4 (IVConCommDataReceived +0xcc)
};
static_assert(offsetof(CPrediction, m_nCommandsPredicted) == 0x38, "CPrediction::m_nCommandsPredicted offset");
static_assert(offsetof(CPrediction, m_Split) == 0x48, "CPrediction::m_Split offset");
static_assert(offsetof(CPrediction, m_bPredictEnabledB) == 0xca, "CPrediction::m_bPredictEnabledB offset");
static_assert(offsetof(CPrediction, m_nDemoFlag) == 0xcd, "CPrediction::m_nDemoFlag offset");
static_assert(offsetof(CPrediction, m_pCopyState) == 0xe0, "CPrediction::m_pCopyState offset");
static_assert(offsetof(CPrediction, m_nDemoCount) == 0xe8, "CPrediction::m_nDemoCount offset");
static_assert(offsetof(CPrediction, m_bDemoOverflow) == 0xf4, "CPrediction::m_bDemoOverflow offset");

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
void CPrediction::PreEntityPacketReceived(int nCommandsAcknowledged) {
    int nPrev = m_nPreviousAckHadErrors;
    int nDiff = nCommandsAcknowledged - nPrev;
    int nExec = (nDiff >= 0) ? nDiff : 0;
    m_nCommandsPredicted = nExec;
    CScopedPredictionLog scope(0, "preentitypacketrec:exec %d->%d [ack %d]", nPrev, nCommandsAcknowledged, nExec);
    m_nPreviousAckHadErrors = nCommandsAcknowledged;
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
