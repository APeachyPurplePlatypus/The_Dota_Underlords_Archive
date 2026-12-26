// src: RTTI (.?AVIGameSystem@@ in server.dll & client.dll);
//      server.dll:0xc3b5a0 / client.dll:0xc80a60 (151 B each).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

class CGameSysVtblBase151 {
public:
    ~CGameSysVtblBase151() {
        m_pVtbl = &g_IGameSystemVtbl;
    }

    void* m_pVtbl; // +0x00
    static void* g_IGameSystemVtbl;
};

class CGlobalGameSystem151 : public CGameSysVtblBase151 {
public:
    ~CGlobalGameSystem151() {
        m_pVtbl = &g_DerivedVtbl;
    }

    uint64_t m_nField08;             // +0x08
    CUtlVectorKV3<uint64_t> m_Vec10; // +0x10..+0x28

    static void* g_DerivedVtbl;
};
static_assert(offsetof(CGlobalGameSystem151, m_Vec10) == 0x10, "m_Vec10");

CGlobalGameSystem151 g_GlobalGameSystem151;

void AtExitDestroyGlobalGameSystem151() {
    g_GlobalGameSystem151.~CGlobalGameSystem151();
}
