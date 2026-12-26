// src: guess - assign CStrongHandleCopyable at +0xa0 by value and tail-call helper 0x7709b0
// client.dll:0x79b790 (351 B, build 552)

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"

template <class T>
class CStrongHandleCopyable : public CStrongHandle<T> {
public:
    CStrongHandleCopyable() = default;

    CStrongHandleCopyable(const CStrongHandleCopyable& rhs) {
        this->m_pBinding = rhs.m_pBinding;
        if (this->m_pBinding) {
            if (this->m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(
                    this->m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(this));
            _InterlockedIncrement(&this->m_pBinding->m_nRefCount.m_value);
        }
    }

    ~CStrongHandleCopyable() {
        if (this->m_pBinding && g_pResourceHandleUtils) {
            if (this->m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
                g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                    this->m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(this));
            --this->m_pBinding->m_nRefCount;
            if (g_pResourceHandleUtils && this->m_pBinding->m_nRefCount == 0)
                g_pResourceHandleUtils->DeleteResource(this->m_pBinding);
            this->m_pBinding = nullptr;
        }
    }

    CStrongHandleCopyable& operator=(const CStrongHandleCopyable& rhs) {
        if (this->m_pBinding != rhs.m_pBinding) {
            if (this->m_pBinding && g_pResourceHandleUtils) {
                if (this->m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
                    g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                        this->m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(this));
                --this->m_pBinding->m_nRefCount;
                if (g_pResourceHandleUtils && this->m_pBinding->m_nRefCount == 0)
                    g_pResourceHandleUtils->DeleteResource(this->m_pBinding);
            }
            this->m_pBinding = rhs.m_pBinding;
            if (this->m_pBinding) {
                if (this->m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
                    g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(
                        this->m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(this));
                _InterlockedIncrement(&this->m_pBinding->m_nRefCount.m_value);
            }
        }
        return *this;
    }
};

struct CStrongHandleOwner79b {
    uint8_t m_Opaque00[0xa0]; // +0x00..+0xa0 // RULE-EXCEPTION: filler-member, opaque owner prefix before +0xa0
    CStrongHandleCopyable<InfoForResourceTypeIMaterial2> m_hMaterial; // +0xa0

    void OnMaterialChanged(); // src: client.dll:0x7709b0
    void SetMaterial(const CStrongHandleCopyable<InfoForResourceTypeIMaterial2>& hMat);
};
static_assert(offsetof(CStrongHandleOwner79b, m_hMaterial) == 0xa0, "m_hMaterial");

void CStrongHandleOwner79b::SetMaterial(const CStrongHandleCopyable<InfoForResourceTypeIMaterial2>& hMat) {
    auto& dst = m_hMaterial;
    dst = CStrongHandleCopyable<InfoForResourceTypeIMaterial2>(hMat);
    OnMaterialChanged();
}
