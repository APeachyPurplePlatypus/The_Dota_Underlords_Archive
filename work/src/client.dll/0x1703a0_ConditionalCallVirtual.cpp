// src: FUN_1703a0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner1703a0;
class CObjAt20;
class CObjAt8;
class CUnkOwner1703a0 {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    CObjAt20* unk_20;  // +0x20; name unknown
    unsigned char ConditionalCallVirtual(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CUnkOwner1703a0, unk_20) == 0x20, "CUnkOwner1703a0::unk_20 offset");
class CObjAt20 {
public:
    unsigned long long unk0;  // layout unknown
    CObjAt8* unk_8;  // +0x8; name unknown
};
static_assert(offsetof(CObjAt20, unk_8) == 0x8, "CObjAt20::unk_8 offset");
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
    virtual void VFunc_35();
    virtual void VFunc_36();
    virtual void VFunc_37();
    virtual void VFunc_38();
    virtual void VFunc_39();
    virtual void VFunc_40();
    virtual void VFunc_41();
    virtual void VFunc_42();
    virtual void VFunc_43();
    virtual void VFunc_44();
    virtual void VFunc_45();
    virtual void VFunc_46();
    virtual void VFunc_47();
    virtual void VFunc_48();
    virtual void VFunc_49();
    virtual void VFunc_50();
    virtual void VFunc_51();
    virtual void VFunc_52(void*, void*, void*);
};
unsigned char CUnkOwner1703a0::ConditionalCallVirtual(void* arg1, void* arg2, void* arg3) {
    if (this->unk_20 == 0) {
        return 1;
    }
    this->unk_20->unk_8->VFunc_52(arg1, arg2, arg3);
    return 1;
}
