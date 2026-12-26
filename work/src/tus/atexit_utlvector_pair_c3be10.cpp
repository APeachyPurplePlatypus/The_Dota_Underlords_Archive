// src: RTTI (.?AVIGameSystem@@ in server.dll);
//      server.dll:0xc3be10 (247 B) - atexit destructor for a global IGameSystem with two CUtlVector<T> members.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

class CGameSysVtblBaseC3BE10 {
public:
    ~CGameSysVtblBaseC3BE10() {
        m_pVtbl = &g_IGameSystemVtbl;
    }

    void* m_pVtbl; // +0x00
    static void* g_IGameSystemVtbl;
};

class CGlobalGameSystemC3BE10 : public CGameSysVtblBaseC3BE10 {
public:
    uint64_t m_aFields08[2];         // +0x08..+0x18
    CUtlVectorKV3<uint64_t> m_Vec18; // +0x18..+0x30
    CUtlVectorKV3<uint64_t> m_Vec30; // +0x30..+0x48
};
static_assert(offsetof(CGlobalGameSystemC3BE10, m_Vec18) == 0x18, "m_Vec18");
static_assert(offsetof(CGlobalGameSystemC3BE10, m_Vec30) == 0x30, "m_Vec30");

CGlobalGameSystemC3BE10 g_GlobalGameSystemC3BE10; // src: server.dll:0x11f0cd0

void AtExitDestroyGlobalGameSystemC3BE10() {
    g_GlobalGameSystemC3BE10.~CGlobalGameSystemC3BE10();
}
