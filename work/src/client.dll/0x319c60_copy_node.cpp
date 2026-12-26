// src: guess - recursive deep copy of 0x38-byte node holding array of 0x68-byte elements
// client.dll:0x319c60 (320 B)

#include <stddef.h>
#include <stdint.h>
#include <string.h>

class IMemAlloc {
public:
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* AllocSized(size_t nSize) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

void* operator new(size_t nSize) {
    return g_pMemAlloc->AllocSized(nSize);
}

void* operator new[](size_t nSize) {
    return g_pMemAlloc->AllocSized(nSize);
}

struct CopyElem68 {
    double m_flValues[13];
};
static_assert(sizeof(CopyElem68) == 0x68, "CopyElem68 size");

struct CopyNode38 {
    CopyElem68* m_pItems;   // +0x00
    int32_t m_nCount;       // +0x08
    int32_t m_nReserved;    // +0x0c
    uint64_t m_nKey;        // +0x10
    CopyNode38* m_pNext;    // +0x18
    int32_t m_nState;       // +0x20
    int32_t m_nAlign;       // +0x24
    void* m_pExtra;         // +0x28
    uint64_t m_nTail;       // +0x30

    void CopyFrom(const CopyNode38& src);
};
static_assert(sizeof(CopyNode38) == 0x38, "CopyNode38 size");

void CopyNode38::CopyFrom(const CopyNode38& src) {
    memset(this, 0, sizeof(*this));
    m_nCount = src.m_nCount;
    m_nKey = src.m_nKey;
    if (m_nCount > 0) {
        m_pItems = new CopyElem68[m_nCount];
        for (int32_t i = 0; i < src.m_nCount; ++i) {
            m_pItems[i] = src.m_pItems[i];
        }
    } else {
        m_pItems = nullptr;
    }
    if (src.m_pNext != nullptr) {
        m_pNext = static_cast<CopyNode38*>(g_pMemAlloc->AllocSized(sizeof(CopyNode38)));
        memset(m_pNext, 0, sizeof(*m_pNext));
        m_pNext->CopyFrom(*src.m_pNext);
    } else {
        m_pNext = nullptr;
    }
    m_nState = 0;
    m_pExtra = nullptr;
}
