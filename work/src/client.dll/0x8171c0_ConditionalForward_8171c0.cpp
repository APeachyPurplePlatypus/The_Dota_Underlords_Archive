// src: FUN_8171c0; owning class unknown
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
    virtual void* VFunc_5(int);
};
extern void* FUN_638e30(int, void*, void*, void*);
extern CTargetObj1* FUN_638e30(int);
void* ConditionalForward_8171c0(void* arg0, void* arg1, void* arg2, void* arg3) {
    void* rv0 = FUN_638e30(0xffffffff, arg1, arg2, arg3);
    if (rv0 != 0) {
        CTargetObj1* rv1 = FUN_638e30(0xffffffff);
        return rv1->VFunc_5(0xffffffff);
    }
    return rv0;
}
