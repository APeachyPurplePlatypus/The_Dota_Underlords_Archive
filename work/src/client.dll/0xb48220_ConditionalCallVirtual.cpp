// src: FUN_b48220; owning class unknown (inventory tag CStylePropertyAlign@panorama)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CUnkOwnerb48220;
class CUnkOwnerb48220 {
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
    virtual unsigned char VFunc_15(void*, void*, void*);
    unsigned char ConditionalCallVirtual(void* arg1, void* arg2, void* arg3);
};
unsigned char CUnkOwnerb48220::ConditionalCallVirtual(void* arg1, void* arg2, void* arg3) {
    if (arg1 == 0) {
        return 2;
    }
    unsigned char rv0 = this->VFunc_15(arg1, arg2, arg3);
    if (rv0 == 0) {
        return 2;
    }
    return 0;
}
