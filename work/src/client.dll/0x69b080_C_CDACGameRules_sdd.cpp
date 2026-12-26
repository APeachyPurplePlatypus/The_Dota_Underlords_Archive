// src: RTTI (.?AVC_CDACGameRules@@ in client.dll:0x69b080, 92 B)
//      client.dll:0x69b0e0 (dtor body), imp:tier0.dll!g_pMemAlloc
// Canonical Source 2 C_CDACGameRules scalar deleting dtor (size 0x128).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

class C_CDACGameRules {
public:
    virtual ~C_CDACGameRules(); // src: client.dll:0x69b0e0
    uint8_t m_aBody[0x120]; // +0x08..+0x128 // RULE-EXCEPTION: filler-member, opaque gamerules body

    static void operator delete(void* p) {
        g_pMemAlloc->Free(p);
    }

    C_CDACGameRules();
};
static_assert(sizeof(C_CDACGameRules) == 0x128, "C_CDACGameRules size");

// Emit implicit scalar deleting dtor (client.dll:0x69b080, 92 B)
C_CDACGameRules::C_CDACGameRules() {}
