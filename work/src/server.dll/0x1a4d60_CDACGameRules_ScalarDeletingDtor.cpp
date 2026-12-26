// src: RTTI (.?AVCDACGameRules@@ in server.dll, vtable scalar deleting destructor);
//      imp:tier0.dll!g_pMemAlloc;
//      size 0x14c0 confirmed by factory allocation server.dll:0x1a40c0.
// Reconstructed Source 2 server CDACGameRules scalar deleting destructor (server.dll:0x1a4d60, 92 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include <stddef.h>
#include <stdint.h>

struct IMemAlloc {
    virtual void AllocSlot0();
    virtual void AllocSlot1();
    virtual void AllocSlot2();
    virtual void AllocSlot3();
    virtual void AllocSlot4();
    virtual void Free(void* pMem);
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

class CDACGameRules {
public:
    CDACGameRules();
    virtual ~CDACGameRules(); // server.dll:0x1a4dc0 (4,121 B)
    static void operator delete(void* pMem) { g_pMemAlloc->Free(pMem); }

    uint8_t m_OpaqueFields[0x14b8]; // RULE-EXCEPTION: filler-member, opaque non-schema CDACGameRules fields (total sizeof 0x14c0 confirmed by server.dll:0x1a40c0)
};
static_assert(sizeof(CDACGameRules) == 0x14c0, "CDACGameRules size");

CDACGameRules::CDACGameRules() {}
