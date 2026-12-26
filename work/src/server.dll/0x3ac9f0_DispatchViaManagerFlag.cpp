// src: FUN_3ac9f0 (server.dll @ 0x3ac9f0, 110 B chain)
// Dispatch-wrapper family (see FUN_91ad30): null-check b, dispatch via manager
// slot 26 with helper(0) as third arg, tail-call FUN_3ac830(a, result, flag).
#include <stdint.h>
#define SLOT(n) virtual void* Unk_##n();
class Manager {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25)
    virtual void* Unk_26(void* b, void* h);   // +0xd0
};
extern Manager* g_pMgr;          // rva 0x125e668
extern void* GetHelper(int);     // rva 0xb15d60
extern void* Tail3ac(void* a, void* r, bool flag);  // rva 0x3ac830
void* Wrapper3ac(void* a, void* b, bool flag) {
    void* r;
    if (!b) {
        r = 0;
    } else {
        r = g_pMgr->Unk_26(b, GetHelper(0));
    }
    return Tail3ac(a, r, flag);
}
