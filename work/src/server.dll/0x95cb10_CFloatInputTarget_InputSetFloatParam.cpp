// src: imp (tier0.dll!g_pMemAlloc), server.dll:0x95cb10 (161 B)
#include <cstdint>

struct IMemAlloc_95cb10 {
    void** m_pVTable;

    void Free(void* pMem) {
        typedef void (*Fn)(IMemAlloc_95cb10*, void*);
        reinterpret_cast<Fn>(m_pVTable[0x28 / 8])(this, pMem);
    }
};

extern "C" __declspec(dllimport) IMemAlloc_95cb10* g_pMemAlloc;

struct CFloatParam_95cb10 {
    uint8_t m_nType;
    uint8_t m_aReserved[3];
    uint32_t m_nSize;
    uint32_t m_nAlloc;
    uint32_t m_nReserved0c;
    union {
        uint64_t m_uRaw;
        uint32_t m_uVal;
        void* m_pHeap;
    };

    explicit CFloatParam_95cb10(float flVal) {
        m_uRaw = 0;
        m_uVal = *reinterpret_cast<uint32_t*>(&flVal);
        m_nSize = 4;
        m_nType = 8;
        m_nAlloc = 4;
    }

    ~CFloatParam_95cb10() {
        if (m_nAlloc > 8) {
            g_pMemAlloc->Free(m_pHeap);
        }
    }
};

extern void DispatchFloatParam_7b2740(void* pSelf, uint64_t hTarget, const char* pszName, CFloatParam_95cb10* pParam, int32_t nFlags);

struct CInputVariant_95cb10 {
    uint8_t m_aHead[0x10];
    union {
        float m_flVal;
        double m_dVal;
    };
    uint16_t m_uType;
};

struct CFloatInputTarget_95cb10 {
    uint8_t m_aPrefix[0x440];
    uint64_t m_hTarget;       // +0x440
    const char* m_pszName;    // +0x448
    float m_flValue;          // +0x450

    void InputSetFloatParam(CInputVariant_95cb10& inputData);
};

void CFloatInputTarget_95cb10::InputSetFloatParam(CInputVariant_95cb10& inputData) {
    float flVal = (inputData.m_uType == 0x22)
        ? static_cast<float>(inputData.m_dVal)
        : inputData.m_flVal;
    m_flValue = flVal;
    if (static_cast<uint32_t>(m_hTarget) != 0) {
        CFloatParam_95cb10 param(flVal);
        const char* pszName = m_pszName ? m_pszName : "";
        DispatchFloatParam_7b2740(this, m_hTarget, pszName, &param, 0);
    }
}
