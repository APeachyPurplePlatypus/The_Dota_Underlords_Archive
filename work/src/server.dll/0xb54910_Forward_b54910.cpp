// src: FUN_b54910; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CTargetObj1;
class CTargetObj2;
class CTargetObj1 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual int VFunc_1(CTargetObj1*);
};
class CTargetObj2 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2(CTargetObj1*);
};
extern CTargetObj2* FUN_b54a40(void*, int);
void Forward_b54910(void* arg0, CTargetObj1* arg1) {
    FUN_b54a40(arg0, arg1->VFunc_1(arg1))->VFunc_2(arg1);
}
