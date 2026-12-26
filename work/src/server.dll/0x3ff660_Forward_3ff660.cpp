// src: FUN_3ff660; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CTargetObj1;
class CObjAt8;
class CObjFromVFunc_18;
class CTargetObj1 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    unsigned long long unk0;  // layout gap; not in schema
    CObjAt8* unk_8;  // +0x8; name unknown
};
static_assert(offsetof(CTargetObj1, unk_8) == 0x8, "CTargetObj1::unk_8 offset");
static_assert(offsetof(CTargetObj1, unk_8) == 0x8, "CTargetObj1::unk_8 offset");
class CObjAt8 {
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
    virtual CObjFromVFunc_18* VFunc_18();
};
class CObjFromVFunc_18 {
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
};
extern void* g_Global_125e688;
extern CTargetObj1* FUN_3f7e90(void*, int, int);
void Forward_3ff660() {
    FUN_3f7e90(g_Global_125e688, 0, 0)->unk_8->VFunc_18()->VFunc_10();
}
