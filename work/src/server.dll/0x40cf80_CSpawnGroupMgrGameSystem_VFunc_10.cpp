// src: FUN_40cf80; RTTI CSpawnGroupMgrGameSystem vtable slot 10
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CSpawnGroupMgrGameSystem {
public:
    int VFunc_10(void* arg1, void* arg2, void* arg3);
};

class CTargetObj1;
class CObjAt0;
class CTargetObj1 {
public:
    CObjAt0* unk_0;  // +0x0; name unknown
};
class CObjAt0 {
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
    virtual int VFunc_18();
};
extern CTargetObj1* FUN_40a500(void*, void*, void*, void*);
int CSpawnGroupMgrGameSystem::VFunc_10(void* arg1, void* arg2, void* arg3) {
    CTargetObj1* rv0 = FUN_40a500(this, arg1, arg2, arg3);
    if (rv0 == 0) {
        return 0;
    }
    if (rv0->unk_0 == 0) {
        return 0;
    }
    return rv0->unk_0->VFunc_18();
}
