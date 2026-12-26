// src: RTTI (.?AVIGameSystem@@ in server.dll);
//      server.dll:0xc455c0 (247 B) - atexit destructor for a global IGameSystem with two CUtlVector<T> members.

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CGameSysVtblBaseC455C0 {
public:
    ~CGameSysVtblBaseC455C0() {
        m_pVtbl = &g_IGameSystemVtbl;
    }

    void* m_pVtbl; // +0x00
    static void* g_IGameSystemVtbl;
};

class CGlobalGameSystemC455C0 : public CGameSysVtblBaseC455C0 {
public:
    uint64_t m_aFields08[2];         // +0x08..+0x18
    CUtlVectorKV3<uint64_t> m_Vec18; // +0x18..+0x30
    CUtlVectorKV3<uint64_t> m_Vec30; // +0x30..+0x48
};
static_assert(offsetof(CGlobalGameSystemC455C0, m_Vec18) == 0x18, "m_Vec18");
static_assert(offsetof(CGlobalGameSystemC455C0, m_Vec30) == 0x30, "m_Vec30");

CGlobalGameSystemC455C0 g_GlobalGameSystemC455C0; // src: server.dll:0x11fa6a8

void AtExitDestroyGlobalGameSystemC455C0() {
    g_GlobalGameSystemC455C0.~CGlobalGameSystemC455C0();
}
