// src: FUN_93a070; owning class unknown (inventory tag CGCNameBaseItemResponse)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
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
    virtual void VFunc_5(CTargetObj1*, void*, void*);
};
unsigned char Call_Virtual_Then_Virtual(void* arg0, CTargetObj1* arg1, void* arg2, void* arg3) {
    arg1->VFunc_5(arg1, arg2, arg3);
    arg1->VFunc_4();
    return 1;
}
