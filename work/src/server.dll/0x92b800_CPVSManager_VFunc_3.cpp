// src: FUN_92b800; RTTI CPVSManager vtable slot 3
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CPVSManager;
class CObjFromVFunc_0;
class CPVSManager {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual CObjFromVFunc_0* VFunc_0();
    CObjFromVFunc_0* VFunc_3(void* arg1, void* arg2, int arg3);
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
    virtual CObjFromVFunc_0* VFunc_7(void*, int);
};
CObjFromVFunc_0* CPVSManager::VFunc_3(void* arg1, void* arg2, int arg3) {
    CObjFromVFunc_0* rv0 = this->VFunc_0();
    if (rv0 != 0) {
        return rv0->VFunc_7(arg2, arg3);
    }
    return rv0;
}
