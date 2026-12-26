// src: RTTI (.?AVIGameSystem@@ in server.dll, client.dll, host.dll);
//      server.dll:0xc44900 (137 B, plus sibling copies in client.dll & host.dll).

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/kv3.h"

class CGameSysVtblBase137 {
public:
    ~CGameSysVtblBase137() {
        m_pVtbl = &g_IGameSystemVtbl;
    }

    void* m_pVtbl; // +0x00
    static void* g_IGameSystemVtbl;
};

class CGlobalGameSystem137 : public CGameSysVtblBase137 {
public:
    uint64_t m_nField08;             // +0x08
    CUtlVectorKV3<uint64_t> m_Vec10; // +0x10..+0x28
};
static_assert(offsetof(CGlobalGameSystem137, m_Vec10) == 0x10, "m_Vec10");

CGlobalGameSystem137 g_GlobalGameSystem137;

void AtExitDestroyGlobalGameSystem137() {
    g_GlobalGameSystem137.~CGlobalGameSystem137();
}
