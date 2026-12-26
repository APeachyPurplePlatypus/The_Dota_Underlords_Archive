// src: FUN_81de00; owning class unknown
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
    virtual void* VFunc_6(void*, int, int);
    virtual void VFunc_7();
    virtual void* VFunc_8(void*);
};
extern CTargetObj1* g_Global_118d6a0;
extern char g_Global_ae7e300;
void* ConditionalCall_Virtual_Then_Virtual() {
    void* rv0 = g_Global_118d6a0->VFunc_6(&g_Global_ae7e300, 0, 0);
    if (rv0 != 0) {
        return g_Global_118d6a0->VFunc_8(rv0);
    }
    return rv0;
}
