// src: FUN_0c85e0; owning class unknown (inventory tag CDAC_Modifier_Jull_HappyHour; stub shared by 690 vtables)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwner0c85e0;
class CUnkOwner0c85e0 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual void VFunc_3();
    virtual unsigned char VFunc_4(void*, void*, void*);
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
    virtual unsigned char VFunc_44();
    unsigned char ConditionalCall_Virtual_Then_Virtual(void* arg1, void* arg2, void* arg3);
};
unsigned char CUnkOwner0c85e0::ConditionalCall_Virtual_Then_Virtual(void* arg1, void* arg2, void* arg3) {
    unsigned char rv0 = this->VFunc_4(arg1, arg2, arg3);
    if ((rv0 & 0x1) != 0) {
        return 1;
    }
    unsigned char rv1 = this->VFunc_44();
    if (rv1 != 0) {
        return 1;
    }
    return rv1;
}
