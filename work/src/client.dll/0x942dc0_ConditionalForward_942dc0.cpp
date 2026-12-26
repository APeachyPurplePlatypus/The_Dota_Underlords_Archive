// src: FUN_942dc0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CUnkOwner942dc0;
class CObjAt8;
class CObjFromVFunc_43;
class CUnkOwner942dc0 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    unsigned long long unk0;  // layout gap; not in schema
    CObjAt8* unk_8;  // +0x8; name unknown
    unsigned char ConditionalForward_942dc0(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CUnkOwner942dc0, unk_8) == 0x8, "CUnkOwner942dc0::unk_8 offset");
static_assert(offsetof(CUnkOwner942dc0, unk_8) == 0x8, "CUnkOwner942dc0::unk_8 offset");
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
    virtual CObjFromVFunc_43* VFunc_43(void*, void*, void*);
};
class CObjFromVFunc_43 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual void VFunc_3();
    virtual void VFunc_4();
    virtual void VFunc_5();
    virtual void VFunc_6();
    virtual void* VFunc_7();
};
extern void FUN_941da0(void*, void*);
unsigned char CUnkOwner942dc0::ConditionalForward_942dc0(void* arg1, void* arg2, void* arg3) {
    CObjFromVFunc_43* rv0 = this->unk_8->VFunc_43(arg1, arg2, arg3);
    if (rv0 != 0) {
        void* rv1 = rv0->VFunc_7();
        if (rv1 != 0) {
            FUN_941da0(this, rv1);
            return 1;
        }
        return 1;
    }
    return 1;
}
