// src: FUN_086d50; owning class unknown (inventory tag ?$CGameSystemStaticFactory@VCUIRootGameSystem@@V1@; stub shared by 50 vtables)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner086d50;
class CObjAt18;
class CUnkOwner086d50 {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    unsigned long long unk10;
    CObjAt18* unk_18;  // +0x18; name unknown
    CObjAt18* CallVirtual(void* arg1, void* arg2);
};
static_assert(offsetof(CUnkOwner086d50, unk_18) == 0x18, "CUnkOwner086d50::unk_18 offset");
class CObjAt18 {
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
    virtual void VFunc_21();
    virtual void VFunc_22();
    virtual void VFunc_23();
    virtual void VFunc_24();
    virtual void VFunc_25();
    virtual void VFunc_26();
    virtual void VFunc_27();
    virtual void VFunc_28();
    virtual void VFunc_29();
    virtual void VFunc_30();
    virtual void VFunc_31();
    virtual void VFunc_32();
    virtual void VFunc_33();
    virtual void VFunc_34();
    virtual void VFunc_35(CObjAt18*, void*);
};
CObjAt18* CUnkOwner086d50::CallVirtual(void* arg1, void* arg2) {
    this->unk_18->VFunc_35(this->unk_18, arg2);
    return this->unk_18;
}
