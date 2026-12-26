// src: disasm, str
#include <cstdint>

struct IMemAlloc {
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free(void* pMem) = 0;
    virtual void* Expand(void* pMem, size_t nSize) = 0;
    virtual size_t GetSize(void* pMem) = 0;
    virtual void FreeEx(void* pMem) = 0;
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

struct CVariantTrigger {
    void* m_pData;
    uint16_t m_nType;
    uint16_t m_nFlags;

    CVariantTrigger() {
        m_nType = 0;
        m_nFlags = 0;
        m_pData = nullptr;
    }

    ~CVariantTrigger() {
        if (m_nFlags & 1) {
            g_pMemAlloc->FreeEx(m_pData);
        }
    }
};

class CTriggerTarget {
public:
    void FireNamedInput(const char* pszInput, void* pActivator, void* pCaller, CVariantTrigger* pVar, int nOutputID);
    void FireTrigger();
};

void CTriggerTarget::FireTrigger() {
    CVariantTrigger var;
    FireNamedInput("Trigger", nullptr, nullptr, &var, 0);
}
