// Reconstructed Source 2 client.dll panorama/utility batch 18 (gem-w1, r12)
// Canonical recipe: MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/panorama_panel2d.h"

extern "C" {
__declspec(dllimport) void ThreadSleep(uint32_t duration);         // src: tier0.dll!ThreadSleep
__declspec(dllimport) uint64_t Plat_GetCPUFrequency();             // src: tier0.dll!Plat_GetCPUFrequency
__declspec(dllimport) void DevMsg(int level, const char* fmt, ...); // src: tier0.dll!DevMsg
__declspec(dllimport) void Coroutine_YieldToMain();                // src: vstdlib.dll!Coroutine_YieldToMain
__declspec(dllimport) void* KeyValuesSystem();                     // src: tier0.dll!KeyValuesSystem
}

namespace panorama {

// =============================================================================
// 1. CUtlRadixTrie node handle helper (client.dll:0xbb99e0, 49 B)
// =============================================================================
struct SRadixNode64 {
    uint64_t m_Words[8];
};
static_assert(sizeof(SRadixNode64) == 0x40, "SRadixNode64 size");

struct SRadixNodeHandle;
class IRadixTrieStorage {
public:
    virtual void v00() = 0;
    virtual SRadixNode64* Base() = 0; // slot 1 (+0x08)
    // src: cls CUtlRadixTrie (client.dll:0xbb99e0)
    SRadixNodeHandle MakeHandle(SRadixNode64* pNode);
};

struct SRadixNodeHandle {
    IRadixTrieStorage* m_pTrie; // +0x00
    int32_t m_nIndex;           // +0x08
    uint32_t m_nTail;           // +0x0c

    SRadixNodeHandle(IRadixTrieStorage* pTrie, SRadixNode64* pNode)
        : m_pTrie(pTrie)
        , m_nIndex(static_cast<int32_t>(pNode - pTrie->Base())) {}
};

// src: cls CUtlRadixTrie (client.dll:0xbb99e0)
SRadixNodeHandle IRadixTrieStorage::MakeHandle(SRadixNode64* pNode) {
    return SRadixNodeHandle(this, pNode);
}

// =============================================================================
// 2-3. CTextInputDaisyWheel virtual handlers (client.dll:0xbbe6e0, 42 B; 0xbbe710, 84 B)
// =============================================================================
struct STextInputEventArg {
    uint32_t m_nUnk00; // +0x00
    uint32_t m_nKey;   // +0x04
};

class ITextInputInner {
public:
    virtual void v00() = 0;
    virtual bool OnKeyEvent(STextInputEventArg* pEvent) = 0; // slot 1 (+0x08)
    virtual void v02() = 0;
    virtual bool OnFocusEvent(void* pArg) = 0;               // slot 3 (+0x18)
};

class IUIEngineTimeExt {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0;
    virtual double GetCurrentTime() = 0; // slot 10 (+0x50)
};

class CTextInputDaisyWheelHandlers {
public:
    uint8_t m_OpaqueHead[0x158]; // +0x00..+0x158 // RULE-EXCEPTION: filler-member, opaque prefix before +0x158
    double m_flOpenTime;         // +0x158
    bool m_bActive;              // +0x160
    uint8_t m_OpaqueMid[0x07];   // +0x161..+0x168 // RULE-EXCEPTION: filler-member, alignment padding before +0x168
    ITextInputInner* m_pInner;   // +0x168

    void Close(bool bFlag); // src: client.dll:0xbb3990

    // src: RTTI (.?AVCTextInputDaisyWheel@panorama@@) (client.dll:0xbbe6e0)
    bool OnKeyDown(STextInputEventArg* pEvent);

    // src: RTTI (.?AVCTextInputDaisyWheel@panorama@@) (client.dll:0xbbe710)
    bool OnActivate(void* pArg);
};
static_assert(offsetof(CTextInputDaisyWheelHandlers, m_flOpenTime) == 0x158, "m_flOpenTime");
static_assert(offsetof(CTextInputDaisyWheelHandlers, m_bActive) == 0x160, "m_bActive");
static_assert(offsetof(CTextInputDaisyWheelHandlers, m_pInner) == 0x168, "m_pInner");

bool CTextInputDaisyWheelHandlers::OnKeyDown(STextInputEventArg* pEvent) {
    if (pEvent->m_nKey == 0x40) {
        Close(true);
        return true;
    }
    return m_pInner->OnKeyEvent(pEvent);
}

bool CTextInputDaisyWheelHandlers::OnActivate(void* pArg) {
    m_bActive = true;
    if (m_flOpenTime == 0.0) {
        m_flOpenTime = reinterpret_cast<IUIEngineTimeExt*>(g_pUIEngine)->GetCurrentTime();
    }
    return m_pInner->OnFocusEvent(pArg);
}

// =============================================================================
// 4. ForwardCallWithDefaultFlags (client.dll:0xbedc80, 46 B)
// =============================================================================
struct SForwardOptions {
    uint16_t m_nFlags; // +0x00
    uint16_t m_nPad02; // +0x02
    uint32_t m_nPad04; // +0x04
    uint64_t m_nExtra; // +0x08
};

void ForwardTarget(void* pObj, void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5, uint16_t nFlags, uint64_t nExtra); // src: client.dll:0xbedcb0

// src: guess - forwards 6 args with zeroed flags and extra value (client.dll:0xbedc80)
void ForwardWithDefaults(void* pObj, void* pArg1, void* pArg2, void* pArg3, void* pArg4, void* pArg5) {
    ForwardTarget(pObj, pArg1, pArg2, pArg3, pArg4, pArg5, 0, 0);
}

// =============================================================================
// 5. CDualVTableObject constructor (client.dll:0xbf9570, 163 B)
// =============================================================================
class IDualBasePrimary {
public:
    virtual ~IDualBasePrimary() {}
};

class IDualBaseSecondary {
public:
    virtual ~IDualBaseSecondary() {}
};

class CDualVTableObject : public IDualBasePrimary, public IDualBaseSecondary {
public:
    // +0x00 primary vftable
    void* m_pUnk08;             // +0x08
    uint16_t m_nUnk10;          // +0x10
    uint8_t m_Pad12[6];         // +0x12..+0x18 // RULE-EXCEPTION: filler-member, alignment padding before +0x18
    void* m_pUnk18;             // +0x18
    void* m_pUnk20;             // +0x20
    void* m_pUnk28;             // +0x28
    // +0x30 secondary vftable
    uint8_t m_OpaqueMid[0x38];  // +0x38..+0x70 // RULE-EXCEPTION: filler-member, opaque prefix before +0x70
    int32_t m_nUnk70;           // +0x70
    uint32_t m_nPad74;          // +0x74
    void* m_pUnk78;             // +0x78
    void* m_pUnk80;             // +0x80

    void Init(void* pArg1, void* pArg2, void* pArg3, void* pArg4, bool bArg5, float flArg6, bool bArg7, float flArg8, void* pArg9); // src: client.dll:0xbf9ec0

    // src: guess - initializes dual-vtable object and invokes Init (client.dll:0xbf9570)
    CDualVTableObject(void* pArg1, void* pArg2, void* pArg3, void* pArg4, bool bArg5, float flArg6, bool bArg7, float flArg8, void* pArg9);
};
static_assert(offsetof(CDualVTableObject, m_nUnk70) == 0x70, "m_nUnk70");
static_assert(offsetof(CDualVTableObject, m_pUnk78) == 0x78, "m_pUnk78");
static_assert(offsetof(CDualVTableObject, m_pUnk80) == 0x80, "m_pUnk80");

CDualVTableObject::CDualVTableObject(void* pArg1, void* pArg2, void* pArg3, void* pArg4, bool bArg5, float flArg6, bool bArg7, float flArg8, void* pArg9)
    : m_pUnk08(nullptr)
    , m_nUnk10(0)
    , m_pUnk18(nullptr)
    , m_pUnk20(nullptr)
    , m_pUnk28(nullptr)
    , m_nUnk70(0)
    , m_pUnk78(nullptr)
    , m_pUnk80(nullptr) {
    Init(pArg1, pArg2, pArg3, pArg4, bArg5, flArg6, bArg7, flArg8, pArg9);
}

// =============================================================================
// 6. CPtrOwnerList::RemoveItem (client.dll:0xbfacc0, 116 B)
// =============================================================================
struct SPtrListInner {
    uint8_t m_OpaqueHead[0x70]; // +0x00..+0x70 // RULE-EXCEPTION: filler-member, opaque prefix before +0x70
    int32_t m_nCount;           // +0x70
    uint32_t m_nPad74;          // +0x74
    void** m_ppItems;           // +0x78

    void FindAndRemove(void* pItem) {
        int32_t nFound = -1;
        for (int32_t i = 0; i < m_nCount; ++i) {
            if (m_ppItems[i] == pItem) {
                nFound = i;
                break;
            }
        }
        if (nFound != -1) {
            int32_t nNumToMove = m_nCount - nFound - 1;
            if (nNumToMove > 0) {
                memmove(&m_ppItems[nFound], &m_ppItems[nFound + 1], static_cast<size_t>(nNumToMove) * sizeof(void*));
            }
            --m_nCount;
        }
    }
};

class CPtrOwnerList {
public:
    uint8_t m_OpaqueHead[0x38]; // +0x00..+0x38 // RULE-EXCEPTION: filler-member, opaque prefix before +0x38
    SPtrListInner* m_pInner;    // +0x38

    // src: guess - finds and removes pointer from inner vector (client.dll:0xbfacc0)
    void RemoveItem(void* pItem);
};

void CPtrOwnerList::RemoveItem(void* pItem) {
    m_pInner->FindAndRemove(pItem);
}

// =============================================================================
// 7. CQueuedDispatchTarget::TryPop (client.dll:0xbfb7a0, 123 B)
// =============================================================================
class CDispatchScheduler {
public:
    uint8_t m_OpaqueHead[0x230]; // +0x00..+0x230 // RULE-EXCEPTION: filler-member, opaque prefix before +0x230
    uint32_t m_nDelaySeconds;    // +0x230

    bool TryAcquire(void* pTarget);                      // src: client.dll:0xc0c2e0
    void ScheduleTimeout(void* pTarget, uint32_t nMs);   // src: client.dll:0xc0c3c0
};

CDispatchScheduler* GetDispatchScheduler(); // src: client.dll:0xc0cbb0

class CQueuedDispatchTarget {
public:
    uint8_t m_OpaqueHead[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque prefix before +0x58
    int32_t m_nCount;           // +0x58
    uint32_t m_nPad5c;          // +0x5c
    void** m_ppItems;           // +0x60

    // src: guess - acquires via scheduler, returns top item, schedules timeout (client.dll:0xbfb7a0)
    bool TryPop(void** ppOut);
};
static_assert(offsetof(CQueuedDispatchTarget, m_nCount) == 0x58, "m_nCount");
static_assert(offsetof(CQueuedDispatchTarget, m_ppItems) == 0x60, "m_ppItems");

bool CQueuedDispatchTarget::TryPop(void** ppOut) {
    *ppOut = nullptr;
    if (!GetDispatchScheduler()->TryAcquire(this)) {
        return false;
    }
    *ppOut = m_ppItems[m_nCount - 1];
    uint32_t nDelay = GetDispatchScheduler()->m_nDelaySeconds;
    if (nDelay != 0) {
        GetDispatchScheduler()->ScheduleTimeout(this, nDelay * 1000);
    }
    return true;
}

// =============================================================================
// 8. CWorkerHost::ShutdownAndDestroy (client.dll:0xbfba50, 121 B)
// =============================================================================
extern uint64_t g_nCurrentFrameToken; // src: client.dll:0x104ec08

struct SWorkerThreadState {
    uint8_t m_OpaqueHead[0x21]; // +0x00..+0x21 // RULE-EXCEPTION: filler-member, opaque prefix before +0x21
    volatile bool m_bRunning;   // +0x21 // volatile: cross-thread worker exit flag polled in loop with ThreadSleep(25)
    uint8_t m_OpaqueMid[0x06];  // +0x22..+0x28 // RULE-EXCEPTION: filler-member, alignment padding before +0x28
    uint64_t m_nStopToken;      // +0x28
};
static_assert(offsetof(SWorkerThreadState, m_bRunning) == 0x21, "m_bRunning");
static_assert(offsetof(SWorkerThreadState, m_nStopToken) == 0x28, "m_nStopToken");

class CWorkerHost {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0;
    virtual void v03() = 0; virtual void v04() = 0; virtual void v05() = 0;
    virtual void DestroySelf(int32_t nFlags) = 0; // slot 6 (+0x30)

    uint8_t m_OpaqueHead[0x28];   // +0x08..+0x30 // RULE-EXCEPTION: filler-member, opaque prefix before +0x30
    int32_t m_nState;             // +0x30
    uint8_t m_OpaqueMid[0xc4];    // +0x34..+0xf8 // RULE-EXCEPTION: filler-member, opaque prefix before +0xf8
    SWorkerThreadState* m_pWorker; // +0xf8

    // src: guess - stops worker thread when in state 7, waits for exit, destroys self (client.dll:0xbfba50)
    void ShutdownAndDestroy();
};
static_assert(offsetof(CWorkerHost, m_nState) == 0x30, "m_nState");
static_assert(offsetof(CWorkerHost, m_pWorker) == 0xf8, "m_pWorker");

void CWorkerHost::ShutdownAndDestroy() {
    if (m_pWorker && m_nState == 7) {
        m_pWorker->m_nStopToken = g_nCurrentFrameToken - 1;
        while (m_pWorker->m_bRunning) {
            ThreadSleep(25);
        }
        m_pWorker = nullptr;
    }
    DestroySelf(1);
}

// =============================================================================
// 9. CCoroutineTask::YieldSlice (client.dll:0xbfc4b0, 123 B)
// =============================================================================
extern void* g_pLastCoroutineContext; // src: client.dll:0x112d960

class CCoroutineTask {
public:
    uint8_t m_OpaqueHead[0x24]; // +0x00..+0x24 // RULE-EXCEPTION: filler-member, opaque prefix before +0x24
    uint32_t m_nFlags;          // +0x24
    uint8_t m_OpaqueMid[0x70];  // +0x28..+0x98 // RULE-EXCEPTION: filler-member, opaque prefix before +0x98
    uint64_t m_nSliceCycles;    // +0x98
    uint64_t m_nTotalCycles;    // +0xa0
    void* m_pContext;           // +0xa8

    // src: imp vstdlib.dll!Coroutine_YieldToMain (client.dll:0xbfc4b0)
    void YieldSlice();
};
static_assert(offsetof(CCoroutineTask, m_nFlags) == 0x24, "m_nFlags");
static_assert(offsetof(CCoroutineTask, m_nSliceCycles) == 0x98, "m_nSliceCycles");
static_assert(offsetof(CCoroutineTask, m_nTotalCycles) == 0xa0, "m_nTotalCycles");
static_assert(offsetof(CCoroutineTask, m_pContext) == 0xa8, "m_pContext");

void CCoroutineTask::YieldSlice() {
    g_pLastCoroutineContext = m_pContext;
    m_nSliceCycles = __rdtsc() - m_nSliceCycles;
    m_nTotalCycles += m_nSliceCycles;
    uint64_t nFreq = Plat_GetCPUFrequency();
    uint64_t nMicros = (m_nSliceCycles / nFreq) * 1000000 + ((m_nSliceCycles % nFreq) * 1000000) / nFreq;
    if (nMicros > 50000) {
        m_nFlags |= 0x20;
    }
    Coroutine_YieldToMain();
}

// =============================================================================
// 10. KeyValues::FindKeyBySymbol (client.dll:0xbfd270, 143 B)
// =============================================================================
class IKeyValuesSystemRaw {
public:
    virtual void v00() = 0; virtual void v01() = 0; virtual void v02() = 0; virtual void v03() = 0;
    virtual void v04() = 0; virtual void v05() = 0; virtual void v06() = 0; virtual void v07() = 0;
    virtual void v08() = 0; virtual void v09() = 0;
    virtual void GetSymbolForCaseInsensitive(int32_t* pOut, uint32_t nKey) = 0; // slot 10 (+0x50)
};

#pragma pack(push, 4)
class CKeyValuesNode {
public:
    CKeyValuesNode* m_pSub;  // +0x00
    uint32_t m_nFlagsAndKey; // +0x08
    CKeyValuesNode* m_pPeer; // +0x0c

    int32_t GetNameSymbol() const {
        uint32_t nKey = m_nFlagsAndKey & 0xffffff;
        if ((m_nFlagsAndKey & 0x20000000) != 0) {
            return static_cast<int32_t>(nKey);
        }
        int32_t nOut;
        reinterpret_cast<IKeyValuesSystemRaw*>(KeyValuesSystem())->GetSymbolForCaseInsensitive(&nOut, nKey);
        return nOut;
    }

    // src: guess - KeyValues::FindKey by case-insensitive symbol (client.dll:0xbfd270)
    CKeyValuesNode* FindKey(int32_t nSymbol);
};
#pragma pack(pop)
static_assert(offsetof(CKeyValuesNode, m_nFlagsAndKey) == 0x08, "m_nFlagsAndKey");
static_assert(offsetof(CKeyValuesNode, m_pPeer) == 0x0c, "m_pPeer");

CKeyValuesNode* CKeyValuesNode::FindKey(int32_t nSymbol) {
    if (!this) {
        return nullptr;
    }
    CKeyValuesNode* pCur = nullptr;
    if ((m_nFlagsAndKey & 0x07000000) == 0 && (m_nFlagsAndKey & 0x40000000) != 0) {
        pCur = m_pSub;
    }
    for (; pCur != nullptr; pCur = pCur->m_pPeer) {
        if (pCur->GetNameSymbol() == nSymbol) {
            return pCur;
        }
    }
    return nullptr;
}

// =============================================================================
// 11. KeyValues::SaveToFile (client.dll:0xc04f30, 189 B)
// =============================================================================
class IFileSystemKV {
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void* Open(const char* pFileName, const char* pOptions, const char* pathID) = 0; // slot 2 (+0x10)
    virtual void Close(void* file) = 0;                                                     // slot 3 (+0x18)
};

class CKeyValuesSaver {
public:
    bool SaveToFile(IFileSystemKV* pFS, void* pFile, int32_t nIndent, int32_t nFilter, bool bWriteAsBinary, bool bWriteEmpty); // src: client.dll:0xc03bf0

    // src: str "KeyValues::SaveToFile: couldn't open file \"%s\" in path \"%s\".\n" (client.dll:0xc04f30)
    bool SaveToFile(IFileSystemKV* pFS, const char* pResourceName, const char* pPathID, bool bWriteAsBinary);
};

bool CKeyValuesSaver::SaveToFile(IFileSystemKV* pFS, const char* pResourceName, const char* pPathID, bool bWriteAsBinary) {
    void* pFile = pFS->Open(pResourceName, "wb", pPathID);
    if (!pFile) {
        DevMsg(1, "KeyValues::SaveToFile: couldn't open file \"%s\" in path \"%s\".\n",
               pResourceName ? pResourceName : "NULL",
               pPathID ? pPathID : "NULL");
        return false;
    }
    SaveToFile(pFS, pFile, 0, 0, bWriteAsBinary, true);
    pFS->Close(pFile);
    return true;
}

// =============================================================================
// 12. CUtlPairVector::FindAndRemove (client.dll:0xc0fe80, 131 B)
// =============================================================================
struct SPair16 {
    void* m_pFirst;  // +0x00
    void* m_pSecond; // +0x08
};
static_assert(sizeof(SPair16) == 0x10, "SPair16 size");

class CUtlPairHolder {
public:
    uint8_t m_OpaqueHead[0x58]; // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque prefix before +0x58
    int32_t m_nCount;           // +0x58
    uint32_t m_nPad5c;          // +0x5c
    SPair16* m_pItems;          // +0x60

    // src: guess - finds and removes matching 16-byte pair entry (client.dll:0xc0fe80)
    void RemovePair(void* pFirst, void* pSecond);
};
static_assert(offsetof(CUtlPairHolder, m_nCount) == 0x58, "m_nCount");
static_assert(offsetof(CUtlPairHolder, m_pItems) == 0x60, "m_pItems");

void CUtlPairHolder::RemovePair(void* pFirst, void* pSecond) {
    int32_t nFound = -1;
    for (int32_t i = 0; i < m_nCount; ++i) {
        if (m_pItems[i].m_pFirst == pFirst && m_pItems[i].m_pSecond == pSecond) {
            nFound = i;
            break;
        }
    }
    if (nFound != -1) {
        int32_t nNumToMove = m_nCount - nFound - 1;
        if (nNumToMove > 0) {
            memmove(&m_pItems[nFound], &m_pItems[nFound + 1], static_cast<size_t>(nNumToMove) * sizeof(SPair16));
        }
        --m_nCount;
    }
}

// =============================================================================
// 13. CMemberFunctor6<CSOAContainer, ...>::operator() (client.dll:0xc149a0, 64 B)
// =============================================================================
class CSOAContainer {
public:
    virtual ~CSOAContainer() {}
};
using SOAContainerFn6 = void (CSOAContainer::*)(int32_t, int32_t, int32_t, int32_t, int32_t, __m128);

class CMemberFunctor6SOAContainer {
public:
    uint8_t m_OpaqueHead[0x20]; // +0x00..+0x20 // RULE-EXCEPTION: filler-member, refcounted base before +0x20
    SOAContainerFn6 m_pfn;      // +0x20
    CSOAContainer* m_pObj;      // +0x28
    int32_t m_nArg0;            // +0x30
    int32_t m_nArg1;            // +0x34
    int32_t m_nArg2;            // +0x38
    int32_t m_nArg3;            // +0x3c
    int32_t m_nArg4;            // +0x40
    uint8_t m_Pad44[0x0c];      // +0x44..+0x50 // RULE-EXCEPTION: filler-member, alignment padding before __m128 +0x50
    __m128 m_vecArg5;           // +0x50

    // src: RTTI (CMemberFunctor6<CSOAContainer, ..., __m128>) (client.dll:0xc149a0)
    void Invoke();
};
static_assert(offsetof(CMemberFunctor6SOAContainer, m_pObj) == 0x28, "m_pObj");
static_assert(offsetof(CMemberFunctor6SOAContainer, m_nArg0) == 0x30, "m_nArg0");
static_assert(offsetof(CMemberFunctor6SOAContainer, m_vecArg5) == 0x50, "m_vecArg5");

void CMemberFunctor6SOAContainer::Invoke() {
    (m_pObj->*m_pfn)(m_nArg0, m_nArg1, m_nArg2, m_nArg3, m_nArg4, m_vecArg5);
}

// =============================================================================
// 14. CUtlHashTableBase constructor (client.dll:0xc06500, 163 B)
// =============================================================================
struct SHashSlot16 {
    uint64_t m_Words[2];
};
static_assert(sizeof(SHashSlot16) == 0x10, "SHashSlot16 size");

class CUtlHashTableBase {
public:
    uint32_t m_nBits1;      // +0x00
    uint32_t m_nMask1;      // +0x04
    uint32_t m_nBits2;      // +0x08
    uint32_t m_nMask2;      // +0x0c
    uint32_t m_nUnk10;      // +0x10
    uint32_t m_nPad14;      // +0x14
    SHashSlot16* m_pMemory; // +0x18
    int32_t m_nAllocCount;  // +0x20
    int32_t m_nGrowSize;    // +0x24
    int32_t m_nBucketCount; // +0x28

    static SHashSlot16* ReallocSlots(SHashSlot16* pMem, bool bNewAlloc, size_t nNewBytes, size_t nOldBytes); // src: client.dll:0xc05b90

    // src: guess - initializes hash table masks and pre-allocates memory (client.dll:0xc06500)
    CUtlHashTableBase(int32_t nInitialSize, int32_t nBucketCount);
};
static_assert(offsetof(CUtlHashTableBase, m_pMemory) == 0x18, "m_pMemory");
static_assert(offsetof(CUtlHashTableBase, m_nAllocCount) == 0x20, "m_nAllocCount");
static_assert(offsetof(CUtlHashTableBase, m_nGrowSize) == 0x24, "m_nGrowSize");
static_assert(offsetof(CUtlHashTableBase, m_nBucketCount) == 0x28, "m_nBucketCount");

CUtlHashTableBase::CUtlHashTableBase(int32_t nInitialSize, int32_t nBucketCount)
    : m_nBits1(11)
    , m_nMask1(0x7ff)
    , m_nBits2(21)
    , m_nMask2(0x1fffff)
    , m_nUnk10(0)
    , m_pMemory(nullptr)
    , m_nAllocCount(0)
    , m_nGrowSize(0)
    , m_nBucketCount(2048) {
    if (m_nAllocCount < nInitialSize && (m_nGrowSize & 0xc0000000) == 0) {
        bool bIsExternal = (m_nGrowSize & 0xc0000000) != 0;
        m_pMemory = ReallocSlots(m_pMemory, !bIsExternal, static_cast<size_t>(nInitialSize) * sizeof(SHashSlot16), static_cast<size_t>(m_nAllocCount) * sizeof(SHashSlot16));
        if ((m_nGrowSize & 0xc0000000) != 0) {
            m_nGrowSize &= 0x3fffffff;
        }
        m_nAllocCount = nInitialSize;
    }
    m_nBucketCount = nBucketCount;
}

} // namespace panorama
