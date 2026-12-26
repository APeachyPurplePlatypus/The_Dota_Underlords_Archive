// src: FUN_7e0f40; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner7e0f40;
class CUnkOwner7e0f40 {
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
    virtual void VFunc_14();
    virtual void VFunc_15();
    virtual void VFunc_16();
    virtual void VFunc_17();
    virtual void VFunc_18();
    virtual void VFunc_19();
    virtual void VFunc_20();
    virtual void VFunc_21();
    virtual void VFunc_22();
    virtual void VFunc_23();
    virtual void VFunc_24();
    virtual void VFunc_25();
    virtual void VFunc_26();
    virtual void* VFunc_27(void*, void*, void*);
    void ConditionalCall_Virtual_Then_FUN_988bd0(void* arg1, void* arg2, void* arg3);
};
extern void FUN_988bd0(void*);
void CUnkOwner7e0f40::ConditionalCall_Virtual_Then_FUN_988bd0(void* arg1, void* arg2, void* arg3) {
    void* rv0 = this->VFunc_27(arg1, arg2, arg3);
    if (rv0 == 0) {
        return;
    }
    FUN_988bd0(this);
}
