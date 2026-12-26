// src: guess - release 2 uint16 handles and 12 CStrongHandles
// client.dll:0x89f540 (211 B, build 552)

#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"

class IHandleManagerA {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual void ReleaseHandle(uint16_t h); // slot 17 (+0x88)
};

class IHandleManagerB {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void ReleaseHandle(uint16_t h); // slot 12 (+0x60)
};

extern IHandleManagerA* g_pHandleManagerA; // src: client.dll:0x111bdc0
extern IHandleManagerB* g_pHandleManagerB; // src: client.dll:0x111bdc8

struct CRenderResourceBatch {
    uint16_t m_hA;      // +0x00
    uint16_t m_hB;      // +0x02
    uint32_t m_nPad04;  // +0x04
    uint64_t m_n08;     // +0x08
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hResources[12]; // +0x10

    void ReleaseAll();
};
static_assert(offsetof(CRenderResourceBatch, m_hResources) == 0x10, "m_hResources");

void CRenderResourceBatch::ReleaseAll() {
    if (m_hA != 0xffff) {
        g_pHandleManagerA->ReleaseHandle(m_hA);
        m_hA = 0xffff;
    }
    if (m_hB != 0xffff) {
        g_pHandleManagerB->ReleaseHandle(m_hB);
        m_hB = 0xffff;
    }
    for (int i = 0; i < 12; ++i) {
        m_hResources[i].~CStrongHandle();
        m_hResources[i].m_pBinding = nullptr;
    }
}
