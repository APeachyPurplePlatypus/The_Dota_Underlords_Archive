// src: FUN_970680 (server.dll @ 0x970680, 106 B chain)
// Dispatch variant: if data and the manager-slot-26 result are both non-null,
// tail-call FUN_970550; otherwise return false. helper(0) as third arg hoists vtable.
#include <stdint.h>

#define SLOT(n) virtual void* Unk_##n();
class Manager {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25)
    virtual void* Unk_26(void* b, void* h);   // +0xd0
};
extern Manager* g_pMgr;             // rva 0x125e668
extern void* GetHelper(int);        // rva 0xb15d60
extern bool Tail97(void* a, void* r);  // rva 0x970550

bool Wrapper97(void* a, void* b) {
    if (b) {
        void* r = g_pMgr->Unk_26(b, GetHelper(0));
        if (r) return Tail97(a, r);
    }
    return false;
}
