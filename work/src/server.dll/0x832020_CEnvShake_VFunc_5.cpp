// src: FUN_832020; RTTI CEnvShake vtable slot 5
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CEnvShake {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    void VFunc_5(void* arg1, void* arg2, void* arg3);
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
    virtual void VFunc_7(unsigned char, void*, int, void*);
};
extern CTargetObj1* g_Global_12b3cb0;
extern char g_Global_af673f8;
extern void FUN_b19690(void*, void*, void*, void*);
void CEnvShake::VFunc_5(void* arg1, void* arg2, void* arg3) {
    FUN_b19690(this, arg1, arg2, arg3);
    g_Global_12b3cb0->VFunc_7(1, &g_Global_af673f8, 0xffffffff, 0);
    return;
}
