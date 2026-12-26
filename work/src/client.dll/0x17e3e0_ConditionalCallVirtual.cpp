// src: FUN_17e3e0; owning class unknown
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CTargetObj1;
class CObjAt0;
class CTargetObj1 {
public:
    CObjAt0* unk_0;  // +0x0; name unknown
};
static_assert(offsetof(CTargetObj1, unk_0) == 0x0, "CTargetObj1::unk_0 offset");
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
    virtual void VFunc_18();
    virtual void VFunc_19();
    virtual void VFunc_20();
    virtual void VFunc_21();
    virtual void VFunc_22();
    virtual void VFunc_23();
    virtual void VFunc_24();
    virtual void VFunc_25();
    virtual void VFunc_26();
    virtual void VFunc_27();
    virtual void VFunc_28();
    virtual void VFunc_29(void*, void*);
};
extern char g_Global_a1052b30;
extern char g_Global_ad31098;
extern "C" __declspec(dllimport) CTargetObj1* SteamInternal_ContextInit(void*, void*, void*, void*);
unsigned char ConditionalCallVirtual(void* arg0, void* arg1, void* arg2, void* arg3) {
    CTargetObj1* rv0 = SteamInternal_ContextInit(&g_Global_a1052b30, arg1, arg2, arg3);
    if (rv0->unk_0 == 0) {
        return 1;
    }
    rv0->unk_0->VFunc_29(&g_Global_ad31098, arg1);
    return 1;
}
