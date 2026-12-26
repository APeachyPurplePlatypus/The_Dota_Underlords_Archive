// src: FUN_8b2540; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CTargetObj1;
class CObjAt0;
class CTargetObj1 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    CObjAt0* unk_0;  // +0x0; name unknown
};
static_assert(offsetof(CTargetObj1, unk_0) == 0x0, "CTargetObj1::unk_0 offset");
static_assert(offsetof(CTargetObj1, unk_0) == 0x0, "CTargetObj1::unk_0 offset");
class CObjAt0 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void* VFunc_1(int, void*, void*);
};
extern CTargetObj1* g_Global_c89748;
extern void FUN_c32910(void*, int, int);
extern int FUN_8b2590(void*);
int ConditionalForward_8b2540(void* arg0, void* arg1, void* arg2, void* arg3) {
    void* rv0 = g_Global_c89748->unk_0->VFunc_1(0x118, arg2, arg3);
    FUN_c32910(rv0, 0, 0x118);
    if (rv0 != 0) {
        return FUN_8b2590(rv0);
    }
    return 0;
}
