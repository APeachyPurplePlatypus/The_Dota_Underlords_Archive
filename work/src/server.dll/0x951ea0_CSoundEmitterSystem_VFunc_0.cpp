// src: FUN_951ea0; RTTI CSoundEmitterSystem vtable slot 0
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CTargetObj1;
class CSoundEmitterSystem;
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
    virtual void VFunc_17();
    virtual void VFunc_18();
    virtual void VFunc_19(void*, void*, void*);
};
class CSoundEmitterSystem {
public:
    unsigned long long unk0;  // layout unknown
    unsigned long long unk8;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    unsigned long long unk78;
    unsigned long long unk80;
    unsigned long long unk88;
    unsigned long long unk90;
    char m_sub_98;
    unsigned char VFunc_0(void* arg1, void* arg2, void* arg3);
};
extern CTargetObj1* g_Global_1254248;
extern char g_Global_aefd260;
extern void FUN_9631e0(void*);
extern void FUN_951ee0(void*);
unsigned char CSoundEmitterSystem::VFunc_0(void* arg1, void* arg2, void* arg3) {
    g_Global_1254248->VFunc_19(&g_Global_aefd260, arg2, arg3);
    FUN_9631e0(&this->m_sub_98);
    FUN_951ee0(this);
    return 1;
}
