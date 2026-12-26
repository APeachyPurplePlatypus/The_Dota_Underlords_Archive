// src: FUN_8ab680; RTTI CViewRender vtable slot 23
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CViewRender {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    int VFunc_23(void* arg1, void* arg2, void* arg3);
};

class CTargetObj1;
class CTargetObj1 {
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
    virtual void VFunc_27();
    virtual void VFunc_28();
    virtual void VFunc_29();
    virtual void VFunc_30();
    virtual void VFunc_31();
    virtual int VFunc_32();
};
extern void* FUN_638e30(int, void*, void*, void*);
extern CTargetObj1* FUN_638e30(int);
int CViewRender::VFunc_23(void* arg1, void* arg2, void* arg3) {
    void* rv0 = FUN_638e30(0xffffffff, arg1, arg2, arg3);
    if (rv0 != 0) {
        CTargetObj1* rv1 = FUN_638e30(0xffffffff);
        return rv1->VFunc_32();
    }
    return 0xffffffff;
}
