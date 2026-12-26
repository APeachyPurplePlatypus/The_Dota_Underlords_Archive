// src: FUN_916340; owning class unknown (inventory tag CPropHMDAvatar)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CTargetObj1;
class CTargetObj2;
class CTargetObj1 {
public:
    unsigned long long unk0;  // layout unknown
    void* unk_8;  // +0x8; name unknown
    void* unk_10;  // +0x10; name unknown
};
static_assert(offsetof(CTargetObj1, unk_8) == 0x8, "CTargetObj1::unk_8 offset");
static_assert(offsetof(CTargetObj1, unk_10) == 0x10, "CTargetObj1::unk_10 offset");
static_assert(offsetof(CTargetObj1, unk_8) == 0x8, "CTargetObj1::unk_8 offset");
static_assert(offsetof(CTargetObj1, unk_10) == 0x10, "CTargetObj1::unk_10 offset");
class CTargetObj2 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual void VFunc_3();
    virtual void VFunc_4();
    virtual void VFunc_5(void*, void*, void*);
};
extern CTargetObj2* g_Global_12538a0;
extern char g_Global_af63bc8;
extern void FUN_920ba0(void*, void*, void*, void*);
void Call_FUN_920ba0_Then_Virtual(void* arg0, CTargetObj1* arg1, void* arg2, void* arg3) {
    FUN_920ba0(arg0, arg1, arg2, arg3);
    g_Global_12538a0->VFunc_5(&g_Global_af63bc8, arg1->unk_8, arg1->unk_10);
}
