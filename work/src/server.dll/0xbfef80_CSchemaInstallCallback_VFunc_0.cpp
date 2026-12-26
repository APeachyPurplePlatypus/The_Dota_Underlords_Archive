// src: FUN_bfef80; RTTI CSchemaInstallCallback vtable slot 0
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CSchemaInstallCallback {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    int VFunc_0(void* arg1);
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
    virtual void VFunc_19();
    virtual void VFunc_20();
    virtual void VFunc_21();
    virtual void VFunc_22();
    virtual void VFunc_23();
    virtual void VFunc_24();
    virtual unsigned char VFunc_25(void*);
};
extern CTargetObj1* g_Global_1254350;
extern void FUN_bffbd0();
int CSchemaInstallCallback::VFunc_0(void* arg1) {
    if (g_Global_1254350 == 0) {
        return 1;
    }
    if (g_Global_1254350->VFunc_25(arg1) == 0) {
        return 1;
    }
    FUN_bffbd0();
    return 0;
}
