// src: FUN_8307b0; RTTI CClientModeGameSystem vtable slot 4
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CClientModeGameSystem {
public:
    void VFunc_4(void* arg1, void* arg2, void* arg3);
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
    virtual void VFunc_10(void*, void*, void*);
};
extern CTargetObj1* g_Global_1162128;
void CClientModeGameSystem::VFunc_4(void* arg1, void* arg2, void* arg3) {
    g_Global_1162128->VFunc_10(arg1, arg2, arg3);
    g_Global_1162128->VFunc_4();
}
