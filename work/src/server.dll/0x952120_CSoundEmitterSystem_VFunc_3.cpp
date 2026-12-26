// src: FUN_952120; RTTI CSoundEmitterSystem vtable slot 3
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CSoundEmitterSystem {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    void VFunc_3(void* arg1);
};

class CTargetObj1;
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
    virtual void VFunc_11();
    virtual void VFunc_12();
    virtual void VFunc_13();
    virtual void VFunc_14();
    virtual void VFunc_15();
    virtual void VFunc_16();
    virtual void* VFunc_17(void*);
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
    virtual void VFunc_15();
    virtual void VFunc_16();
    virtual void VFunc_17();
    virtual void VFunc_18();
    virtual void VFunc_19(void*);
};
extern CTargetObj1* g_Global_1254548;
extern CTargetObj2* g_Global_1253d78;
extern char g_Global_a11fa590;
extern void FUN_71cc60(void*);
void CSoundEmitterSystem::VFunc_3(void* arg1) {
    g_Global_1253d78->VFunc_19(g_Global_1254548->VFunc_17(arg1));
    FUN_71cc60(&g_Global_a11fa590);
}
