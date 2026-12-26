// src: FUN_811370; owning class unknown (inventory tag CSimpleCamera; stub shared by 6 vtables)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner811370;
class CUnkOwner811370 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual void VFunc_3();
    virtual void VFunc_4();
    virtual void VFunc_5();
    virtual void VFunc_6();
    virtual void VFunc_7();
    virtual void VFunc_8();
    virtual void VFunc_9();
    virtual void VFunc_10();
    virtual void VFunc_11();
    virtual void VFunc_12();
    virtual void VFunc_13();
    virtual void* VFunc_14(void*, void*, void*);
    void* Call_Virtual_Then_FUN_ad5e90(void* arg1, void* arg2, void* arg3);
};
extern void FUN_ad5e90(void*, void*);
void* CUnkOwner811370::Call_Virtual_Then_FUN_ad5e90(void* arg1, void* arg2, void* arg3) {
    void* rv0 = this->VFunc_14(arg1, arg2, arg3);
    FUN_ad5e90(rv0, arg1);
    return arg1;
}
