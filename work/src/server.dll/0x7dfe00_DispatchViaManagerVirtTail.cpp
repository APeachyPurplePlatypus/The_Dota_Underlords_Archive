// src: FUN_7dfe00 (server.dll @ 0x7dfe00, 97 B chain)
// Same dispatch body as FUN_91ad30 (global manager vtable slot 26, helper(0) as
// the third arg), but the tail is a virtual call on the context's slot 39.
#include <stdint.h>

#define SLOT(n) virtual void* Unk_##n();
class Manager {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25)
    virtual void* Unk_26(void* b, void* h);   // +0xd0
};
class Ctx {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38)
    virtual void* Unk_39(void* r);   // +0x138
};
extern Manager* g_pMgr;          // guess: global manager, rva 0x125e668
extern void* GetHelper(int);     // rva 0xb15d60 (magic-statics getter)

void* Wrapper7d(Ctx* a, void* b) {
    void* r;
    if (!b) {
        r = 0;
    } else {
        r = g_pMgr->Unk_26(b, GetHelper(0));
    }
    return a->Unk_39(r);
}
