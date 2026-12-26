// src: FUN_897410; RTTI CSoundEmitterSystem vtable slot 0
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CSoundEmitterSystem {
public:
    unsigned char VFunc_0(void* arg1, void* arg2);
};

class CTargetObj1;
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
    virtual void VFunc_19(void*, void*);
};
extern CTargetObj1* g_Global_111bb48;
extern char g_Global_ae99708;
unsigned char CSoundEmitterSystem::VFunc_0(void* arg1, void* arg2) {
    g_Global_111bb48->VFunc_19(&g_Global_ae99708, arg2);
    return 1;
}
