// src: RTTI (.?AV?$CInterpolatedVarArrayBase@M$0A@$00V?$CGlobalInterpolationLerpFuncs@M@@@@,
//            .?AV?$CInterpolatedVarArrayBase@VVector@@$0A@$00V?$CGlobalInterpolationLerpFuncs@VVector@@@@@@,
//            .?AV?$CInterpolatedVarArrayBase@UEnableRenderingInfo_t@@$0A@$00V?$CGlobalInterpolationLerpFuncs@UEnableRenderingInfo_t@@@@@@)
// Reconstructed Source 2 CInterpolatedVarArrayBase<T>::~CInterpolatedVarArrayBase()
// (client.dll:0x2590a0..0x2591c9, 297 B coalesced 3-chunk CHAININFO, across client.dll + server.dll).
// Compiler: MSVC 14.29 (`--profile valve`)

#include <stddef.h>
#include <stdint.h>

struct IMemAlloc {
    virtual void v0();
    virtual void* Alloc(size_t nSize);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void Free(void* pMem);                          // slot 5 (+0x28)
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void FreeRegion(uint8_t nRegion, void* pMem);   // slot 10 (+0x50)
};

__declspec(dllimport) extern IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

struct CHistoryRingBuffer {
    void* m_pData;
    uint32_t m_nHeadIdx : 6;
    uint32_t m_nStride : 7;
    uint32_t m_nCount : 6;
    uint32_t m_nCapacity : 6;
    uint32_t m_nFlags : 7;
    int32_t m_nLastHead;
    uint64_t m_nMeta0;
    uint64_t m_nMeta1;

    void Clear() {
        m_nHeadIdx = 0;
        m_nCount = 0;
        m_nLastHead = -1;
    }

    ~CHistoryRingBuffer() {
        m_nCapacity = 0;
        if (m_pData) {
            void** pAligned = reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(m_pData) & ~static_cast<uintptr_t>(7));
            g_pMemAlloc->FreeRegion(0x37, pAligned[-1]);
        }
        m_pData = nullptr;
        Clear();
    }
};
static_assert(sizeof(CHistoryRingBuffer) == 0x20, "CHistoryRingBuffer size");

class IInterpolatedVar {
public:
    virtual ~IInterpolatedVar() {}
};

template <typename T>
class CInterpolatedVarArrayBase : public IInterpolatedVar {
public:
    T* m_pValue;
    CHistoryRingBuffer* m_pHistory;
    int32_t m_nHistoryCount;
    int32_t m_nLastNetworkedTick;
    uint8_t m_nType;
    uint8_t m_nMaxCountBits;
    uint8_t m_nFlags;
    int8_t m_nDebugIndex;

    int GetNumHistories() const {
        return (m_nType & 0x20) ? 2 : 1;
    }

    CHistoryRingBuffer* GetHistory(int nIndex) {
        if (nIndex == 0) {
            return m_pHistory;
        }
        if (m_nType & 0x20) {
            return &m_pHistory[1];
        }
        return nullptr;
    }

    // client.dll:0x2590a0..0x2591c9 (297 B coalesced CHAININFO)
    virtual ~CInterpolatedVarArrayBase() override {
        for (int i = 0; i < GetNumHistories(); ++i) {
            CHistoryRingBuffer* pHist = GetHistory(i);
            if (pHist) {
                pHist->Clear();
            }
        }
        delete[] m_pHistory;
        g_pMemAlloc->Free(m_pValue);
    }
};

template class CInterpolatedVarArrayBase<float>;
