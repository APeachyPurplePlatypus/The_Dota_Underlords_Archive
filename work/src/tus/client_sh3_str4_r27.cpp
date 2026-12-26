// src: guess - struct holding 3 strong resource handles, 4 CUtlStrings (0xaf4d00 purge, 0xbf6490 copy-assign), and a bool flag
// client.dll:0x852d00 (376 B) StrongHandles3Str4_t::~StrongHandles3Str4_t
// client.dll:0x8507a0 (536 B) StrongHandles3Str4_t::operator=

#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"

namespace {

struct UtlStr8_t {
    const char* m_pString;

    void Purge();                                // src: client.dll:0xaf4d00
    UtlStr8_t& operator=(const UtlStr8_t& rhs);  // src: client.dll:0xbf6490

    ~UtlStr8_t() {
        if (m_pString) {
            Purge();
        }
    }
};
static_assert(sizeof(UtlStr8_t) == 0x08, "UtlStr8_t size");

static inline void AssignStrongHandle(
    CStrongHandle<InfoForResourceTypeIMaterial2>& dst,
    const CStrongHandle<InfoForResourceTypeIMaterial2>& src) {
    if (dst.m_pBinding && g_pResourceHandleUtils) {
        if (dst.m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
            g_pResourceHandleUtils->ResourceReferenceLeakTracking_Release(
                dst.m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(&dst));
        --dst.m_pBinding->m_nRefCount;
        if (g_pResourceHandleUtils && dst.m_pBinding->m_nRefCount == 0)
            g_pResourceHandleUtils->DeleteResource(dst.m_pBinding);
        dst.m_pBinding = nullptr;
    }
    dst.m_pBinding = src.m_pBinding;
    if (dst.m_pBinding) {
        if (dst.m_pBinding->m_nFlags & RESOURCE_BINDING_TRACKLEAKS)
            g_pResourceHandleUtils->ResourceReferenceLeakTracking_AddRef(
                dst.m_pBinding, RLTG_STRONGHANDLE, reinterpret_cast<uintptr_t>(&dst));
        _InterlockedIncrement(&dst.m_pBinding->m_nRefCount.m_value);
    }
}

} // namespace

struct StrongHandles3Str4_t {
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes0; // +0x00
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes1; // +0x08
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hRes2; // +0x10
    UtlStr8_t m_sField0;                                  // +0x18
    UtlStr8_t m_sField1;                                  // +0x20
    UtlStr8_t m_sField2;                                  // +0x28
    UtlStr8_t m_sField3;                                  // +0x30
    bool m_bFlag;                                         // +0x38

    ~StrongHandles3Str4_t();
    StrongHandles3Str4_t& operator=(const StrongHandles3Str4_t& rhs);
};
static_assert(offsetof(StrongHandles3Str4_t, m_sField0) == 0x18, "m_sField0");
static_assert(offsetof(StrongHandles3Str4_t, m_sField3) == 0x30, "m_sField3");
static_assert(offsetof(StrongHandles3Str4_t, m_bFlag) == 0x38, "m_bFlag");

StrongHandles3Str4_t::~StrongHandles3Str4_t() {
}

StrongHandles3Str4_t& StrongHandles3Str4_t::operator=(const StrongHandles3Str4_t& rhs) {
    AssignStrongHandle(m_hRes0, rhs.m_hRes0);
    AssignStrongHandle(m_hRes1, rhs.m_hRes1);
    AssignStrongHandle(m_hRes2, rhs.m_hRes2);
    m_sField0 = rhs.m_sField0;
    m_sField1 = rhs.m_sField1;
    m_sField2 = rhs.m_sField2;
    m_sField3 = rhs.m_sField3;
    m_bFlag = rhs.m_bFlag;
    return *this;
}
