// src: RTTI .?AVCSharedObjectTypeCache@GCSDK@@; client.dll:0xa96190 (346 B, 7 chained chunks),
//      vtable 0xcb5810 slot 0 scalar deleting destructor (2-DLL twin: client.dll, server.dll).
//      Body: delete each m_vecObjects element via its scalar deleting dtor, Purge the vector,
//      then operator delete(this, sizeof) when the scalar-deleting flag (edx) is set.
//      Sibling: work/src/server.dll/0xb544a0_CSharedObjectTypeCache_Dtor.cpp (plain dtor).
// Compiler: MSVC 14.29.30148 (--profile valve), flags /Iwork/include.

#include <stddef.h>
#include <stdint.h>

#include "source2/gcsdk_shared_object_type_cache.h"

namespace GCSDK {

// client.dll:0xa96190 (346 B, 7 chunks) - scalar deleting destructor, vtable slot 0.
GCSDK::CSharedObjectTypeCache::~CSharedObjectTypeCache() {
    for (int32_t i = 0; i < m_vecObjects.Count(); ++i) {
        CSharedObject** pp = m_vecObjects.Base();
        CSharedObject* pObj = pp[i];
        pp[i] = nullptr;
        delete pObj;
    }
    m_vecObjects.Purge();
}

} // namespace GCSDK
