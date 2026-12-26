// src: disasm (server.dll:0xb01d10, 116 B)
#include <cstdint>

struct CBitSource_b01d10 {
    int32_t GetBitCount() const;
};

class CBitMaskMerger_b01d10 {
public:
    uint64_t m_aPreMaskFields[5];
    const uint32_t* m_pMaskBits;
    uint16_t m_nMaskBitCount;
    uint16_t m_aMidMaskFields[31];
    const CBitSource_b01d10* m_pSource;
    const uint32_t* m_pSourceBits;
    uint64_t m_aPostSourceFields[42];
    uint32_t* m_pOutputBits;

    void MergeUnmaskedBits();
};
static_assert(__builtin_offsetof(CBitMaskMerger_b01d10, m_pMaskBits) == 0x28, "mask");
static_assert(__builtin_offsetof(CBitMaskMerger_b01d10, m_nMaskBitCount) == 0x30, "maskcnt");
static_assert(__builtin_offsetof(CBitMaskMerger_b01d10, m_pSource) == 0x70, "src");
static_assert(__builtin_offsetof(CBitMaskMerger_b01d10, m_pSourceBits) == 0x78, "srcbits");
static_assert(__builtin_offsetof(CBitMaskMerger_b01d10, m_pOutputBits) == 0x1d0, "out");

void CBitMaskMerger_b01d10::MergeUnmaskedBits() {
    int32_t nCount = m_pSource->GetBitCount();
    for (int32_t i = 0; i < nCount; ++i) {
        size_t nWord = static_cast<size_t>(i) >> 5;
        uint32_t nMask = 1u << (i & 31);
        if ((m_pSourceBits[nWord] & nMask) != 0) {
            if (static_cast<uint32_t>(i) >= m_nMaskBitCount || !m_pMaskBits || (m_pMaskBits[nWord] & nMask) == 0) {
                m_pOutputBits[nWord] |= nMask;
            }
        }
    }
}
