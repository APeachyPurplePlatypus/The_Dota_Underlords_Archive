// src: FUN_91ad30 (server.dll @ 0x91ad30, 92 B chain)
// Wrapper: if the data pointer is null, tail with 0; otherwise dispatch through
// the global manager's vtable slot 26 (helper(0) evaluated as the third arg,
// which hoists the vtable load above the helper call), then tail-call FUN_91a200.
#include <stdint.h>

#define SLOT(n) virtual void* Unk_##n();
class Manager {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25)
    virtual void* Unk_26(void* b, void* h);   // +0xd0
};
extern Manager* g_pMgr;             // guess: global manager, rva 0x125e668
extern void* GetHelper(int);        // rva 0xb15d60 (magic-statics getter)
extern void* Tail91(void* a, void* r);  // rva 0x91a200

void* Wrapper91(void* a, void* b) {
    void* r;
    if (!b) {
        r = 0;
    } else {
        r = g_pMgr->Unk_26(b, GetHelper(0));
    }
    return Tail91(a, r);
}
