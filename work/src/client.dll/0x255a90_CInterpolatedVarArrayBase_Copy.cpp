// src: RTTI (.?AV?$CInterpolatedVarArrayBase@UEnableRenderingInfo_t@@$0A@$00V?$CGlobalInterpolationLerpFuncs@UEnableRenderingInfo_t@@@@@@,
//            .?AV?$CInterpolatedVarArrayBase@M$0A@$00V?$CGlobalInterpolationLerpFuncs@M@@@@,
//            .?AV?$CInterpolatedVar@VVector@@@@)
// Reconstructed Source 2 CInterpolatedVarArrayBase<T>::Copy(IInterpolatedVar* pIn)
// (client.dll:0x255a90..0x255d51, 705 B coalesced 3-chunk CHAININFO across client.dll + server.dll).
// Compiler: MSVC 14.29 (`--profile valve`)

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

struct SampleHeader_t {
    float m_flTime;
    int16_t m_nSlot;
    int16_t m_nFlags;
};
static_assert(sizeof(SampleHeader_t) == 8, "SampleHeader_t size");

struct Vector3f { float x, y, z; };
struct Quaternion4f { float x, y, z, w; };

inline int FindLowestBitSet(uint32_t uMask) {
    if (uMask == 0) {
        return -1;
    }
    unsigned long nBit;
    if (!_BitScanForward(&nBit, uMask)) {
        return -1;
    }
    return static_cast<int>(nBit);
}

template <typename T>
struct CHistoryRingBuffer {
    void* m_pData;
    uint32_t m_nHeadIdx : 6;
    uint32_t m_nElemCount : 6;
    uint32_t m_bTrivialCopy : 1;
    uint32_t m_nCount : 6;
    uint32_t m_nCapacity : 6;
    uint32_t m_nFlags : 7;
    uint32_t m_nFreeSlotMask;
    uint32_t m_nMeta0;
    uint32_t m_nMeta1;
    uint64_t m_nMeta2;

    void Clear() {
        m_nHeadIdx = 0;
        m_nCount = 0;
        m_nFreeSlotMask = 0xFFFFFFFFu;
    }

    int WrapIndex(int nIdx) const {
        int nCap = static_cast<int>(m_nCapacity);
        if (nIdx >= nCap) {
            nIdx -= nCap;
        }
        return nIdx;
    }

    SampleHeader_t* Headers() const {
        return static_cast<SampleHeader_t*>(m_pData);
    }

    T* ValuesBase() const {
        return reinterpret_cast<T*>(Headers() + m_nCapacity);
    }

    T* GetSampleData(int nLogicalIdx) const {
        int nRingIdx = WrapIndex(static_cast<int>(m_nHeadIdx) + nLogicalIdx);
        uint32_t nOff = static_cast<uint32_t>(Headers()[nRingIdx].m_nSlot) * m_nElemCount;
        return ValuesBase() + nOff;
    }

    void EnsureCapacity(int nMinCapacity); // src: client.dll:0x2586c0

    void PushBack() {
        EnsureCapacity(static_cast<int>(m_nCount) + 1);
        m_nCount = m_nCount + 1;
        int nEnd = static_cast<int>(m_nHeadIdx) + static_cast<int>(m_nCount);
        int nTail = nEnd - 1;
        if (nEnd > static_cast<int>(m_nCapacity)) {
            nTail -= static_cast<int>(m_nCapacity);
        }
        int nFreeSlot = FindLowestBitSet(m_nFreeSlotMask);
        m_nFreeSlotMask &= ~(1 << nFreeSlot);
        Headers()[nTail].m_nSlot = static_cast<int16_t>(nFreeSlot);
    }
};
static_assert(sizeof(CHistoryRingBuffer<uint32_t>) == 0x20, "CHistoryRingBuffer size");

class IInterpolatedVar {
public:
    virtual void Copy(IInterpolatedVar* pIn) = 0;
};

template <typename T>
class CInterpolatedVarArrayBase : public IInterpolatedVar {
public:
    T* m_pValue;
    CHistoryRingBuffer<T>* m_pHistory;
    int32_t m_nHistoryCount;
    int32_t m_nLastNetworkedTick;
    uint8_t m_nType;
    uint8_t m_nMaxCountBits;
    uint8_t m_nFlags;
    int8_t m_nDebugIndex;

    int GetNumHistories() const {
        return (m_nType & 0x20) ? 2 : 1;
    }

    CHistoryRingBuffer<T>* GetHistory(int nIndex) {
        if (nIndex == 0) {
            return m_pHistory;
        }
        if (m_nType & 0x20) {
            return &m_pHistory[1];
        }
        return nullptr;
    }

    // client.dll:0x255a90..0x255d51 (705 B coalesced CHAININFO)
    virtual void Copy(IInterpolatedVar* pIn) override {
        CInterpolatedVarArrayBase<T>* pSrc = static_cast<CInterpolatedVarArrayBase<T>*>(pIn);
        if (!pSrc) {
            return;
        }
        if ((pSrc->m_nMaxCountBits & 0x3F) != (m_nMaxCountBits & 0x3F)) {
            return;
        }
        m_nHistoryCount = pSrc->m_nHistoryCount;
        for (int h = 0; h < GetNumHistories(); ++h) {
            CHistoryRingBuffer<T>* pSrcHist = pSrc->GetHistory(h);
            CHistoryRingBuffer<T>* pDstHist = pSrc->GetHistory(h);
            if (!pSrcHist) {
                continue;
            }
            pDstHist->m_nMeta0 = pSrcHist->m_nMeta0;
            pDstHist->Clear();
            for (int i = 0; i < static_cast<int>(pSrcHist->m_nCount); ++i) {
                const T* pSrcVals = pSrcHist->GetSampleData(i);
                pDstHist->PushBack();
                int nDstIdx = static_cast<int>(pDstHist->m_nCount) - 1;
                int nDstRing = pDstHist->WrapIndex(static_cast<int>(pDstHist->m_nHeadIdx) + nDstIdx);
                int nSrcRing = pSrcHist->WrapIndex(static_cast<int>(pSrcHist->m_nHeadIdx) + i);
                pDstHist->Headers()[nDstRing].m_flTime = pSrcHist->Headers()[nSrcRing].m_flTime;
                T* pDstVals = pDstHist->ValuesBase() + static_cast<uint32_t>(pDstHist->Headers()[nDstRing].m_nSlot) * pDstHist->m_nElemCount;
                if (pDstHist->m_bTrivialCopy) {
                    memcpy(pDstVals, pSrcVals, static_cast<size_t>(pDstHist->m_nElemCount) * sizeof(T));
                } else {
                    for (int j = 0; j < static_cast<int>(pDstHist->m_nElemCount); ++j) {
                        pDstVals[j] = pSrcVals[j];
                    }
                }
            }
        }
    }
};

template class CInterpolatedVarArrayBase<uint32_t>;
template class CInterpolatedVarArrayBase<uint64_t>;
template class CInterpolatedVarArrayBase<Vector3f>;
template class CInterpolatedVarArrayBase<Quaternion4f>;
