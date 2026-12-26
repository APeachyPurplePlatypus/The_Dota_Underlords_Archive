// src: FUN_a5e650; RTTI CTEExplosion vtable slot 1
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CTargetObj1;
class CTEExplosion;
class CTargetObj2;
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
    virtual void VFunc_11(void*, void*, void*);
};
class CTEExplosion {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    unsigned long long unk0;  // vtable pointer slot; not in schema
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    char m_sub_48;
    void VFunc_1(void* arg1, void* arg2, void* arg3);
};
class CTargetObj2 {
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
    virtual void VFunc_15(int, unsigned char, void*, void*, void*, long long);
};
extern CTargetObj1* g_Global_12544f0;
extern void* g_Global_12bbdd8;
extern CTargetObj2* g_Global_12be0b0;
void CTEExplosion::VFunc_1(void* arg1, void* arg2, void* arg3) {
    CTargetObj1* lg_12544f0 = g_Global_12544f0;
    CTargetObj2* lg_12be0b0 = g_Global_12be0b0;
    void* lg_12bbdd8 = g_Global_12bbdd8;
    lg_12544f0->VFunc_11(lg_12bbdd8, arg2, arg3);
    lg_12be0b0->VFunc_15(0xffffffff, 1, arg1, lg_12bbdd8, &this->m_sub_48, 0x50);
    return;
}
