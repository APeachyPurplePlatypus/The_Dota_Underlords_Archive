// src: server.dll CStrongHandle & CNetworkVar Wave 30 (3 canonical 14.29.30148 /GL funcs = 1,037 B):
//      0xa6f750 CDynamicPropStrongHandles::~CDynamicPropStrongHandles (329 B, /GL LTCG)
//      0x9019a0 CNetworkStrongHandle658::SetMaterial (354 B, /GL LTCG)
//      0x7f3280 CNetworkStrongHandle650::SetMaterial (354 B, /GL LTCG)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <new>
#include <stddef.h>
#include <stdint.h>

#include "source2/networkvar.h"
#include "source2/resource_strong_handle.h"

template <typename T>
class CCopyableStrongHandle {
public:
    CCopyableStrongHandle() : m_pBinding(nullptr) {}
    CCopyableStrongHandle(const CCopyableStrongHandle& other) : m_pBinding(other.m_pBinding) {
        if (m_pBinding) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS) {
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(
                    m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(this));
            }
            _InterlockedIncrement(&m_pBinding->m_nRefCount.m_value);
        }
    }
    ~CCopyableStrongHandle() {
        if (m_pBinding && g_pResourceHandleUtils) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS) {
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                    m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(this));
            }
            --m_pBinding->m_nRefCount;
            if (g_pResourceHandleUtils && m_pBinding->m_nRefCount == 0) {
                g_pResourceHandleUtils->DeleteResource(m_pBinding);
            }
        }
    }
    CCopyableStrongHandle& operator=(const CCopyableStrongHandle& other) {
        if (m_pBinding && g_pResourceHandleUtils) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS) {
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                    m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(this));
            }
            --m_pBinding->m_nRefCount;
            if (g_pResourceHandleUtils && m_pBinding->m_nRefCount == 0) {
                g_pResourceHandleUtils->DeleteResource(m_pBinding);
            }
        }
        m_pBinding = other.m_pBinding;
        if (m_pBinding) {
            if (m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS) {
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(
                    m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(this));
            }
            _InterlockedIncrement(&m_pBinding->m_nRefCount.m_value);
        }
        return *this;
    }

    ResourceHandle_t m_pBinding;
};

// ============================================================================
// 1. server.dll:0xa6f750 (329 B, /GL) — CDynamicPropStrongHandles dtor
// ============================================================================
class CDynamicPropBase {
public:
    virtual ~CDynamicPropBase(); // src: server.dll:0x7194b0
    uint64_t m_aPropFields[(0xb38 - 8) / 8];
};
static_assert(sizeof(CDynamicPropBase) == 0xb38, "CDynamicPropBase size");

class CDynamicPropStrongHandles : public CDynamicPropBase {
public:
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hHandleA; // +0xb38
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hHandleB; // +0xb40
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hHandleC; // +0xb48

    virtual ~CDynamicPropStrongHandles() = default;
};
static_assert(offsetof(CDynamicPropStrongHandles, m_hHandleA) == 0xb38, "m_hHandleA");

// ============================================================================
// 2 & 3. server.dll:0x9019a0 (354 B) & 0x7f3280 (354 B) — CNetworkVar<CStrongHandle> setters
// ============================================================================
class CNetEntityHost {
public:
    virtual void S0();  virtual void S1();  virtual void S2();  virtual void S3();
    virtual void S4();  virtual void S5();  virtual void S6();  virtual void S7();
    virtual void S8();  virtual void S9();  virtual void S10(); virtual void S11();
    virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
    virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nIndex, ChangeAccessorFieldPathIndex_t nChain) = 0; // slot 20 = +0xa0
};

template <size_t kOffset>
class CNetworkStrongHandleEntity : public CNetEntityHost {
public:
    uint64_t m_aEntityState[(kOffset - 8) / 8];
    CCopyableStrongHandle<InfoForResourceTypeIMaterial2> m_hMaterial;
};

void SetMaterial_9019a0(CNetworkStrongHandleEntity<0x658>* pEnt, const CCopyableStrongHandle<InfoForResourceTypeIMaterial2>& hNew)
{
    CCopyableStrongHandle<InfoForResourceTypeIMaterial2>* pField = &pEnt->m_hMaterial;
    CCopyableStrongHandle<InfoForResourceTypeIMaterial2> hTmp(hNew);
    if (pField->m_pBinding != hTmp.m_pBinding) {
        NetworkVarStateChanged<CNetEntityHost>(pField, 0x658, ChangeAccessorFieldPathIndex_t());
        *pField = hTmp;
    }
}

void SetMaterial_7f3280(CNetworkStrongHandleEntity<0x650>* pEnt, const CCopyableStrongHandle<InfoForResourceTypeIMaterial2>& hNew)
{
    CCopyableStrongHandle<InfoForResourceTypeIMaterial2>* pField = &pEnt->m_hMaterial;
    CCopyableStrongHandle<InfoForResourceTypeIMaterial2> hTmp(hNew);
    if (pField->m_pBinding != hTmp.m_pBinding) {
        NetworkVarStateChanged<CNetEntityHost>(pField, 0x650, ChangeAccessorFieldPathIndex_t());
        *pField = hTmp;
    }
}

void ConstructWave30(void* pMem)
{
    new (pMem) CDynamicPropStrongHandles();
}
