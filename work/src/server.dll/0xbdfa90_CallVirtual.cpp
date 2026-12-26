// src: FUN_bdfa90; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CUnkOwnerbdfa90;
class CTargetObj1;
class CUnkOwnerbdfa90 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    unsigned long long unk0;  // layout gap; not in schema
    void* unk_8;  // +0x8; name unknown
    void CallVirtual(void* arg1);
};
static_assert(offsetof(CUnkOwnerbdfa90, unk_8) == 0x8, "CUnkOwnerbdfa90::unk_8 offset");
static_assert(offsetof(CUnkOwnerbdfa90, unk_8) == 0x8, "CUnkOwnerbdfa90::unk_8 offset");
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
    virtual void VFunc_17(void*);
};
extern "C" __declspec(dllimport) CTargetObj1* KeyValuesSystem(void*, void*);
void CUnkOwnerbdfa90::CallVirtual(void* arg1) {
    KeyValuesSystem(this, arg1)->VFunc_17(this->unk_8);
}
