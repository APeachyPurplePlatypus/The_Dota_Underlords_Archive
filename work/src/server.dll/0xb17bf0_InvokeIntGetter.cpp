// src: guess - invoke getter callback and convert result into VariantSlot_t (server.dll:0xb17bf0, 151 B, 2-DLL twin)
#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Slot00() = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Slot02() = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void* Slot04() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

struct VariantVal_t {
    union {
        int m_nInt;
        void* m_pData;
    };
    int16_t m_nType;    // +0x08
    uint16_t m_nFlags;  // +0x0a
    uint32_t m_nPad;    // +0x0c

    VariantVal_t() : m_nType(0x0d), m_nFlags(0) {}
    VariantVal_t(int nVal) : m_nInt(nVal), m_nType(0x0d), m_nFlags(0) {}
    ~VariantVal_t() {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(m_pData);
        }
    }
    void AssignTo(VariantVal_t* pOut); // src: server.dll:0xa3130
    void SetType(int nType);           // src: server.dll:0xa0f30
};
static_assert(sizeof(VariantVal_t) == 0x10, "VariantVal_t size");

typedef const int* (*GetterCallback_t)(void* pObj, int* pTmp);

bool InvokeIntGetter(GetterCallback_t pfn, void* pObj, int nUnused, int nMode, VariantVal_t* pOut) {
    (void)nUnused;
    if (nMode != 0 || !pOut || !pObj)
        return false;

    {
        int tmp;
        VariantVal_t val;
        const int* pVal = pfn(pObj, &tmp);
        val.m_nInt = *pVal;
        val.AssignTo(pOut);
    }

    int16_t t = pOut->m_nType;
    if (t == 3 || t == 4 || t == 0x19 || t == 0x1b || t == 0x27) {
        pOut->SetType(0);
    }
    return true;
}
