// src: FUN_b59b90; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CTargetObj1;
class CObjFromVFunc_21;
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
    virtual CObjFromVFunc_21* VFunc_21(void*, void*, void*);
};
class CObjFromVFunc_21 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual void VFunc_3();
    virtual void VFunc_4();
    virtual float VFunc_5(unsigned char);
};
extern CTargetObj1* g_Global_1121670;
extern void FUN_b5c810(void*, float);
unsigned char Forward_b59b90(void* arg0, void* arg1, void* arg2, void* arg3) {
    CObjFromVFunc_21* rv0 = g_Global_1121670->VFunc_21(arg1, arg2, arg3);
    float rv1 = rv0->VFunc_5(1);
    FUN_b5c810(arg0, rv1);
    return 0;
}
