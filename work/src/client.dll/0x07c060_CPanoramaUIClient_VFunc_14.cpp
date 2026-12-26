// src: FUN_07c060; RTTI CPanoramaUIClient vtable slot 14
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CPanoramaUIClient {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    void* VFunc_14(void* arg1, void* arg2, void* arg3);
};

class CTargetObj1;
class CObjAt0;
class CTargetObj1 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    CObjAt0* unk_0;  // +0x0; name unknown
};
static_assert(offsetof(CTargetObj1, unk_0) == 0x0, "CTargetObj1::unk_0 offset");
class CObjAt0 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void* VFunc_1(int, void*, void*);
};
extern CTargetObj1* g_Global_c89748;
extern void* FUN_af5db0(void*, void*, void*);
void* CPanoramaUIClient::VFunc_14(void* arg1, void* arg2, void* arg3) {
    void* rv0 = g_Global_c89748->unk_0->VFunc_1(0x20, arg2, arg3);
    if (rv0 != 0) {
        return FUN_af5db0(rv0, arg1, arg2);
    }
    return rv0;
}
