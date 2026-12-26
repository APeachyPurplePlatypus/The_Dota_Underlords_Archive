// src: FUN_722720; RTTI CGameParticleManager vtable slot 9
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CGameParticleManager {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    void VFunc_9(void* arg1, void* arg2, void* arg3);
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
    virtual void VFunc_11(void*, void*, void*);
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
    virtual void VFunc_15(int, int, void*, void*, void*, long long);
};
extern CTargetObj1* g_Global_12544f0;
extern void* g_Global_12b36f8;
extern CTargetObj2* g_Global_12be0b0;
void CGameParticleManager::VFunc_9(void* arg1, void* arg2, void* arg3) {
    void* lg_12b36f8 = g_Global_12b36f8;
    CTargetObj2* lg_12be0b0 = g_Global_12be0b0;
    CTargetObj1* lg_12544f0 = g_Global_12544f0;
    lg_12544f0->VFunc_11(lg_12b36f8, arg2, arg3);
    lg_12be0b0->VFunc_15(0, 0, arg1, lg_12b36f8, arg2, 0xc8);
    return;
}
