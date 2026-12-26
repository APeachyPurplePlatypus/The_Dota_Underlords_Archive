// src: FUN_8173d0; owning class unknown (inventory tag CBaseCameraManager; stub shared by 2 vtables)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner8173d0;
class CObjAt28;
class CUnkOwner8173d0 {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    CObjAt28* unk_28;  // +0x28; name unknown
    unsigned char ConditionalCallVirtual(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CUnkOwner8173d0, unk_28) == 0x28, "CUnkOwner8173d0::unk_28 offset");
static_assert(offsetof(CUnkOwner8173d0, unk_28) == 0x28, "CUnkOwner8173d0::unk_28 offset");
class CObjAt28 {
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
    virtual void VFunc_18();
    virtual void VFunc_19();
    virtual void VFunc_20();
    virtual unsigned char VFunc_21(void*, void*, void*);
};
unsigned char CUnkOwner8173d0::ConditionalCallVirtual(void* arg1, void* arg2, void* arg3) {
    if (this->unk_28 == 0) {
        return 0;
    }
    unsigned char rv0 = this->unk_28->VFunc_21(arg1, arg2, arg3);
    if (rv0 == 0) {
        return 0;
    }
    return 1;
}
