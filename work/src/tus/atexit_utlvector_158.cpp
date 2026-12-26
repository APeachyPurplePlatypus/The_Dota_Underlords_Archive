// src: guess - atexit destructor for a global polymorphic class with one CUtlVector<T> and singleton reset
//      (server.dll:0xc43bf0 / client.dll:0xc804e0, 158 B each).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

class CGlobalSysBase158 {
public:
    ~CGlobalSysBase158() {
        m_pVtbl = &g_BaseVtbl;
    }

    void* m_pVtbl; // +0x00
    static void* g_BaseVtbl;
};

class CGlobalSys158 : public CGlobalSysBase158 {
public:
    ~CGlobalSys158() {
        m_pVtbl = &g_DerivedVtbl;
        g_pSingleton = nullptr;
    }

    uint64_t m_nField08;             // +0x08
    CUtlVectorKV3<uint64_t> m_Vec10; // +0x10..+0x28

    static void* g_DerivedVtbl;
    static CGlobalSys158* g_pSingleton;
};
static_assert(offsetof(CGlobalSys158, m_Vec10) == 0x10, "m_Vec10");

CGlobalSys158 g_GlobalSys158;

void AtExitDestroyGlobalSys158() {
    g_GlobalSys158.~CGlobalSys158();
}
