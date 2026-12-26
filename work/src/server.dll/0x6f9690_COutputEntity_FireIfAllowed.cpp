// src: RTTI (.?AVCDevtestHierarchy2@@, server.dll:0x6f9690, 107 B)
#include <cstdint>

class IMemAlloc_6f9690 {
public:
    virtual void v0() = 0; virtual void v1() = 0; virtual void v2() = 0;
    virtual void v3() = 0; virtual void v4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28 (slot 5)
};

extern "C" __declspec(dllimport) IMemAlloc_6f9690* g_pMemAlloc;

struct CVariant_6f9690 {
    void* m_pData;
    uint16_t m_nType;
    uint16_t m_nFlags;

    CVariant_6f9690() {
        m_nType = 0;
        m_nFlags = 0;
        m_pData = nullptr;
    }
    ~CVariant_6f9690() {
        if ((m_nFlags & 1u) != 0) {
            g_pMemAlloc->Free(m_pData);
        }
    }
};

struct CEntityIOOutput_6f9690 {
    void FireOutput(void* pActivator, void* pCaller, const CVariant_6f9690* pValue, float flDelay);
};

class COutputEntity_6f9690 {
public:
    uint8_t m_aPreReady[0x20a];
    uint8_t m_bReady;
    uint8_t m_aMidReady[0x7d];
    uint32_t m_nEntityFlags;
    uint8_t m_aPostFlags[0x3f4];
    CEntityIOOutput_6f9690 m_OnTrigger;

    void FireIfAllowed(void* pUnused, bool bCheckReady);
};
static_assert(__builtin_offsetof(COutputEntity_6f9690, m_bReady) == 0x20a, "ready");
static_assert(__builtin_offsetof(COutputEntity_6f9690, m_nEntityFlags) == 0x288, "flags");
static_assert(__builtin_offsetof(COutputEntity_6f9690, m_OnTrigger) == 0x680, "out");

void COutputEntity_6f9690::FireIfAllowed(void* pUnused, bool bCheckReady) {
    (void)pUnused;
    if (static_cast<bool>((m_nEntityFlags >> 27) & 1u)) {
        return;
    }
    if (bCheckReady && !m_bReady) {
        return;
    }
    CVariant_6f9690 val;
    m_OnTrigger.FireOutput(this, this, &val, 0.0f);
}
