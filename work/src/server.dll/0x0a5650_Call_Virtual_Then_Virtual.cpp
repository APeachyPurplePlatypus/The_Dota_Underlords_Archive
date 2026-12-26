// src: FUN_0a5650; no RTTI vtable contains this rva (checked), owner class unknown -> free function
// guess: receiver is only known by its vtable slot 3 (returns the object whose slot 24 is called)
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CObjWithVFunc_3;
class CObjFromVFunc_3;
class CObjWithVFunc_3 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1();
    virtual void VFunc_2();
    virtual CObjFromVFunc_3* VFunc_3(void*);
};
class CObjFromVFunc_3 {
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
    virtual void VFunc_24(void*);
};
void* FUN_0a5650(CObjWithVFunc_3* self, void* arg1) {
    self->VFunc_3(arg1)->VFunc_24(arg1);
    return arg1;
}
