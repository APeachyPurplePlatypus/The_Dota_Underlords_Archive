// src: FUN_92b960; RTTI CPVSManager vtable slot 8
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CPVSManager;
class CObjFromVFunc_0;
class CPVSManager {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual CObjFromVFunc_0* VFunc_0(void*, void*, void*);
    CObjFromVFunc_0* VFunc_8(void* arg1, void* arg2, void* arg3);
};
class CObjFromVFunc_0 {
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
    virtual CObjFromVFunc_0* VFunc_11(void*);
};
CObjFromVFunc_0* CPVSManager::VFunc_8(void* arg1, void* arg2, void* arg3) {
    CObjFromVFunc_0* rv0 = this->VFunc_0(arg1, arg2, arg3);
    if (rv0 != 0) {
        return rv0->VFunc_11(arg2);
    }
    return rv0;
}
