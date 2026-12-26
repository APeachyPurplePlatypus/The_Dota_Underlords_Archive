// src: FUN_372db0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CTargetObj1;
class CTargetObj2;
class CObjAt0;
class CTargetObj1 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0(int, void*);
};
class CTargetObj2 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    CObjAt0* unk_0;  // +0x0; name unknown
};
static_assert(offsetof(CTargetObj2, unk_0) == 0x0, "CTargetObj2::unk_0 offset");
static_assert(offsetof(CTargetObj2, unk_0) == 0x0, "CTargetObj2::unk_0 offset");
class CObjAt0 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual void VFunc_3();
    virtual void VFunc_4();
    virtual void VFunc_5(CTargetObj1*);
};
extern CTargetObj2* g_Global_c4c5a8;
void ConditionalCall_Virtual_Then_Virtual(void* arg0, CTargetObj1* arg1, void* arg2) {
    if (arg1 != 0) {
        arg1->VFunc_0(0, arg2);
        g_Global_c4c5a8->unk_0->VFunc_5(arg1);
        return;
    }
}
