// src: FUN_1a40c0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CTargetObj1;
class CObjAt0;
class CTargetObj1 {
public:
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
extern CTargetObj1* g_Global_c4c5a8;
extern void FUN_c05190(void*, int, int);
extern void FUN_1a4540(void*);
void ConditionalForward_1a40c0(void* arg0, void* arg1, void* arg2, void* arg3) {
    void* rv0 = g_Global_c4c5a8->unk_0->VFunc_1(0x14c0, arg2, arg3);
    FUN_c05190(rv0, 0, 0x14c0);
    if (rv0 == 0) {
        return;
    }
    FUN_1a4540(rv0);
}
