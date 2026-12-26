// src: RTTI (.?AVC_BaseViewModel@@, .?AVC_BaseAnimatingOverlay@@, .?AVCViewEffects@@,
//            .?AV?$CAsyncDataCache@UEventDataCacheKey_t@@VCMsgGCToClientEventInfo@@@@,
//            .?AV?$CAsyncDataCache@HVCMsgPuzzleLeaderboardHistogramList@@@@)
//      in client.dll (build 552)
// r20 wave 1: client.dll destructors & scalar deleting destructors.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

#include "source2/tier1/utlvector.h"

void operator delete(void* pMem, size_t nSize) noexcept;

// --- client.dll:0x7b6eb0 (260 B) ---
// src: RTTI (.?AVC_BaseViewModel@@, .?AVC_BaseAnimatingOverlay@@, .?AVC_BaseAnimating@@,
//            .?AVIPredictionCopyable@@, .?AVIParticlePropertyOuter@@, .?AVIAttachmentOverride@@)
class IHandleEntity {
public:
    virtual ~IHandleEntity() {}
};

class IPredictionCopyable {
public:
    virtual ~IPredictionCopyable() = default;
};

class IParticlePropertyOuter {
public:
    virtual ~IParticlePropertyOuter() = default;
};

class C_BaseAnimating : public IHandleEntity {
public:
    virtual ~C_BaseAnimating(); // src: client.dll:0x081f60
    uint8_t m_State08[0x30]; // +0x08..+0x37 // RULE-EXCEPTION: filler-member, opaque base prefix before +0x38
};

class C_BaseAnimatingOverlay : public C_BaseAnimating, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    virtual ~C_BaseAnimatingOverlay() {}
    uint8_t m_State48[0x850]; // +0x48..+0x897 // RULE-EXCEPTION: filler-member, opaque C_BaseAnimatingOverlay body
};
static_assert(sizeof(C_BaseAnimatingOverlay) == 0x898, "C_BaseAnimatingOverlay size");

class IAttachmentOverride {
public:
    virtual ~IAttachmentOverride() = default;
};

class C_BaseViewModel : public C_BaseAnimatingOverlay, public IAttachmentOverride {
public:
    uint8_t m_State8A0[0x70];         // +0x8a0..+0x90f // RULE-EXCEPTION: filler-member, opaque C_BaseViewModel state
    CUtlVector<void*> m_vecEntries;   // +0x910..+0x927

    virtual ~C_BaseViewModel(); // scalar deleting dtor @ client.dll:0x7b6eb0
};
static_assert(offsetof(C_BaseViewModel, m_vecEntries) == 0x910, "m_vecEntries offset");
static_assert(sizeof(C_BaseViewModel) == 0x928, "C_BaseViewModel size");

C_BaseViewModel::~C_BaseViewModel() {}

// --- client.dll:0x8a6c00 (388 B) ---
// src: RTTI (.?AVCViewEffects@@)
struct ViewEffectEntryR20 {
    uint8_t m_Data[0x18]; // RULE-EXCEPTION: filler-member, opaque 0x18-byte entry freed with sized delete
};
static_assert(sizeof(ViewEffectEntryR20) == 0x18, "ViewEffectEntryR20 size");

struct ViewEffectsHelperR20 {
    uint8_t m_Data[0x20]; // RULE-EXCEPTION: filler-member, opaque helper destroyed at client.dll:0x70d160
    ~ViewEffectsHelperR20(); // src: client.dll:0x70d160
};

class CViewEffects {
public:
    CUtlVector<ViewEffectEntryR20*> m_vecEffects; // +0x08..+0x1f
    CUtlVector<void*> m_vecB;                     // +0x20..+0x37
    uint64_t m_nReserved38;                       // +0x38
    uint64_t m_nReserved40;                       // +0x40
    CUtlVector<void*> m_vecC;                     // +0x48..+0x5f
    uint8_t m_State60[0x28];                      // +0x60..+0x87 // RULE-EXCEPTION: filler-member, opaque CViewEffects state
    ViewEffectsHelperR20 m_Helper;                // +0x88

    virtual ~CViewEffects(); // src: client.dll:0x8a6c00
};
static_assert(offsetof(CViewEffects, m_vecEffects) == 0x08, "m_vecEffects offset");
static_assert(offsetof(CViewEffects, m_vecB) == 0x20, "m_vecB offset");
static_assert(offsetof(CViewEffects, m_vecC) == 0x48, "m_vecC offset");
static_assert(offsetof(CViewEffects, m_Helper) == 0x88, "m_Helper offset");

CViewEffects::~CViewEffects() {
    for (int i = m_vecEffects.Count() - 1; i >= 0; --i) {
        delete m_vecEffects[i];
    }
    m_vecEffects.Purge();
}

// --- client.dll:0x11f2b0 & 0x1fe330 (261 B x2 = 522 B) ---
// src: RTTI (.?AV?$CAsyncDataCache@UEventDataCacheKey_t@@VCMsgGCToClientEventInfo@@@@,
//            .?AV?$CAsyncDataCache@HVCMsgPuzzleLeaderboardHistogramList@@@@)
struct EventDataCacheKey_t {};
class CMsgGCToClientEventInfo {};
class CMsgPuzzleLeaderboardHistogramList {};

class IVirtualDeleteObjR20 {
public:
    virtual ~IVirtualDeleteObjR20() {}
};

struct AsyncRefCountBaseR20 {
    virtual void _Destroy() = 0;
    virtual void _Delete_this() = 0;
    // volatile: MSVC std::_Ref_count_base atomic reference count accessed via _InterlockedExchangeAdd
    volatile long m_Uses;  // +0x08
    // volatile: MSVC std::_Ref_count_base atomic weak count accessed via _InterlockedExchangeAdd
    volatile long m_Weaks; // +0x0c
};

struct AsyncSharedFlagR20 {
    bool* m_pFlag;               // +0x00
    AsyncRefCountBaseR20* m_pRep; // +0x08

    ~AsyncSharedFlagR20() {
        AsyncRefCountBaseR20* pRep = m_pRep;
        if (pRep) {
            if (_InterlockedExchangeAdd(&pRep->m_Uses, -1) == 1) {
                pRep->_Destroy();
                if (_InterlockedExchangeAdd(&pRep->m_Weaks, -1) == 1) {
                    pRep->_Delete_this();
                }
            }
        }
    }
};

struct AsyncCacheEntryBaseR20 {
    IVirtualDeleteObjR20* m_pValue;
};

struct AsyncCacheTreeNodeR20 {
    int32_t m_nLeft;
    int32_t m_nRight;
    int32_t m_nParent;
    int32_t m_nTag;
    uint64_t m_nKey;
    AsyncCacheEntryBaseR20* m_pEntry;
};
static_assert(sizeof(AsyncCacheTreeNodeR20) == 0x20, "AsyncCacheTreeNodeR20 size");

struct AsyncCacheMapR20 {
    void* m_pLessFunc;                                      // +0x00
    CUtlMemory<AsyncCacheTreeNodeR20, int32_t> m_Elements;  // +0x08..+0x17
    int32_t m_nRoot;                                        // +0x18
    int32_t m_nNumElements;                                 // +0x1c
    int32_t m_nFirstFree;                                   // +0x20
    int32_t m_nLastAlloc;                                   // +0x24

    bool IsValidIndex(int32_t i) const {
        return i >= 0 && i < m_Elements.m_nAllocationCount && i <= m_nLastAlloc &&
               m_Elements.m_pMemory[i].m_nLeft != i;
    }

    void DestroyAll(); // src: client.dll:0x123d80
    void RemoveAll();  // src: client.dll:0x126d30

    ~AsyncCacheMapR20() {
        RemoveAll();
    }
};

template <class TKey, class TVal>
class CAsyncDataCache {
public:
    AsyncCacheMapR20 m_Map;     // +0x08..+0x2f
    uint64_t m_nReserved30;     // +0x30
    AsyncSharedFlagR20 m_Alive; // +0x38..+0x47

    virtual ~CAsyncDataCache(); // src: client.dll:0x11f2b0 / 0x1fe330
};
typedef CAsyncDataCache<EventDataCacheKey_t, CMsgGCToClientEventInfo> EventDataCacheR20;
static_assert(offsetof(EventDataCacheR20, m_Map) == 0x08, "m_Map offset");
static_assert(offsetof(EventDataCacheR20, m_Alive) == 0x38, "m_Alive offset");

template <class TKey, class TVal>
CAsyncDataCache<TKey, TVal>::~CAsyncDataCache() {
    *m_Alive.m_pFlag = false;
    for (int32_t i = 0; i < m_Map.m_Elements.m_nAllocationCount; ++i) {
        if (m_Map.IsValidIndex(i)) {
            AsyncCacheEntryBaseR20* pEntry = m_Map.m_Elements.m_pMemory[i].m_pEntry;
            delete pEntry->m_pValue;
            m_Map.m_Elements.m_pMemory[i].m_pEntry->m_pValue = nullptr;
        }
    }
    m_Map.DestroyAll();
}

template class CAsyncDataCache<EventDataCacheKey_t, CMsgGCToClientEventInfo>;
template class CAsyncDataCache<int, CMsgPuzzleLeaderboardHistogramList>;

void ForceEmitWave1R20(
    C_BaseViewModel* pVM,
    CViewEffects* pVE,
    CAsyncDataCache<EventDataCacheKey_t, CMsgGCToClientEventInfo>* pC1,
    CAsyncDataCache<int, CMsgPuzzleLeaderboardHistogramList>* pC2) {
    delete pVM;
    pVE->~CViewEffects();
    pC1->~CAsyncDataCache();
    pC2->~CAsyncDataCache();
}
