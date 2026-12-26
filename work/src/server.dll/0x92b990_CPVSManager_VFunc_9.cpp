// src: FUN_92b990; RTTI CPVSManager vtable slot 9
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CPVSManager;
class CTargetObj1;
class CPVSManager {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual CTargetObj1* VFunc_0();
    void VFunc_9(void* arg1, void* arg2, void* arg3);
};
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
    virtual void VFunc_12(void*, void*);
};
void CPVSManager::VFunc_9(void* arg1, void* arg2, void* arg3) {
    CTargetObj1* rv0 = this->VFunc_0();
    if (rv0 == 0) {
        return;
    }
    rv0->VFunc_12(arg2, arg3);
    return;
}
