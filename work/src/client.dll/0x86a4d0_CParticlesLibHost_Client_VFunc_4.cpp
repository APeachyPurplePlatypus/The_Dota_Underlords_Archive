// src: FUN_86a4d0; RTTI CParticlesLibHost_Client vtable slot 4
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CTargetObj1;
class CParticlesLibHost_Client;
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
    virtual unsigned char VFunc_15(void*, void*, void*);
};
class CParticlesLibHost_Client {
public:
    unsigned long long unk0;  // layout unknown
    unsigned char unk_8;  // +0x8; name unknown
    unsigned char VFunc_4(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CParticlesLibHost_Client, unk_8) == 0x8, "CParticlesLibHost_Client::unk_8 offset");
static_assert(offsetof(CParticlesLibHost_Client, unk_8) == 0x8, "CParticlesLibHost_Client::unk_8 offset");
extern CTargetObj1* g_Global_1162128;
unsigned char CParticlesLibHost_Client::VFunc_4(void* arg1, void* arg2, void* arg3) {
    unsigned char rv0 = g_Global_1162128->VFunc_15(arg1, arg2, arg3);
    if (rv0 == 0) {
        return 0;
    }
    if (this->unk_8 == 0) {
        return 0;
    }
    return 1;
}
