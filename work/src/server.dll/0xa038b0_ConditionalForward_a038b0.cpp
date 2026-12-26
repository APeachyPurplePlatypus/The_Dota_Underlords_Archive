// src: FUN_a038b0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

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
    virtual void* VFunc_18();
};
extern CTargetObj1* g_Global_1254240;
extern void FUN_bb8400(void*);
extern void FUN_bbcab0(void*);
void ConditionalForward_a038b0() {
    if (g_Global_1254240 != 0) {
        void* rv0 = g_Global_1254240->VFunc_18();
        FUN_bb8400(rv0);
        void* rv2 = g_Global_1254240->VFunc_18();
        FUN_bbcab0(rv2);
        return;
    }
}
